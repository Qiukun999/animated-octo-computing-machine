#define ASIO_DISABLE_SSL
#include "database.h"
#include <iostream>
#include <fstream>
#include <sstream>

Database::Database(const std::string& path) : db(nullptr), db_path(path) {}

Database::~Database() {
    if (db) {
        sqlite3_close(db);
    }
}

bool Database::init() {
    int rc = sqlite3_open(db_path.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "无法打开数据库: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // 读取并执行初始化SQL脚本
    std::ifstream sql_file("src/database/init_db.sql");
    if (!sql_file.is_open()) {
        // 尝试从上级目录读取
        sql_file.open("../src/database/init_db.sql");
        if (!sql_file.is_open()) {
            std::cerr << "无法打开初始化脚本" << std::endl;
            return false;
        }
    }

    std::stringstream buffer;
    buffer << sql_file.rdbuf();
    std::string sql = buffer.str();

    char* err_msg = nullptr;
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL错误: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        return false;
    }

    return true;
}

bool Database::execute(const std::string& sql) {
    char* err_msg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL错误: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        return false;
    }
    return true;
}

crow::json::wvalue Database::query(const std::string& sql) {
    crow::json::wvalue result;
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        result["error"] = sqlite3_errmsg(db);
        return result;
    }

    std::vector<crow::json::wvalue> rows;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        crow::json::wvalue row;
        int col_count = sqlite3_column_count(stmt);

        for (int i = 0; i < col_count; i++) {
            std::string col_name = sqlite3_column_name(stmt, i);
            int col_type = sqlite3_column_type(stmt, i);

            switch (col_type) {
                case SQLITE_INTEGER:
                    row[col_name] = sqlite3_column_int(stmt, i);
                    break;
                case SQLITE_FLOAT:
                    row[col_name] = sqlite3_column_double(stmt, i);
                    break;
                case SQLITE_TEXT:
                    row[col_name] = std::string(reinterpret_cast<const char*>(sqlite3_column_text(stmt, i)));
                    break;
                case SQLITE_NULL:
                    row[col_name] = nullptr;
                    break;
            }
        }
        rows.push_back(std::move(row));
    }

    sqlite3_finalize(stmt);
    result["data"] = std::move(rows);
    return result;
}

// 课程相关实现
crow::json::wvalue Database::getCourses(int user_id) {
    std::string sql = "SELECT * FROM course WHERE user_id = " + std::to_string(user_id) + " ORDER BY semester DESC";
    return query(sql);
}

crow::json::wvalue Database::getCourse(int id) {
    std::string sql = "SELECT * FROM course WHERE id = " + std::to_string(id);
    return query(sql);
}

bool Database::addCourse(const crow::json::rvalue& course) {
    std::stringstream ss;
    ss << "INSERT INTO course (user_id, course_name, semester, credit, course_type, teacher, remark) VALUES ("
       << 1 << ", '"
       << course["course_name"].s() << "', '"
       << course["semester"].s() << "', "
       << course["credit"].d() << ", '"
       << course["course_type"].s() << "', '"
       << course["teacher"].s() << "', '"
       << course["remark"].s() << "')";
    return execute(ss.str());
}

bool Database::updateCourse(int id, const crow::json::rvalue& course) {
    std::stringstream ss;
    ss << "UPDATE course SET "
       << "course_name = '" << course["course_name"].s() << "', "
       << "semester = '" << course["semester"].s() << "', "
       << "credit = " << course["credit"].d() << ", "
       << "course_type = '" << course["course_type"].s() << "', "
       << "teacher = '" << course["teacher"].s() << "', "
       << "remark = '" << course["remark"].s() << "' "
       << "WHERE id = " << id;
    return execute(ss.str());
}

bool Database::deleteCourse(int id) {
    std::string sql = "DELETE FROM course WHERE id = " + std::to_string(id);
    return execute(sql);
}

// 成绩相关实现
crow::json::wvalue Database::getGrades(int user_id) {
    std::string sql = "SELECT g.*, c.course_name, c.credit FROM grade g "
                      "JOIN course c ON g.course_id = c.id "
                      "WHERE g.user_id = " + std::to_string(user_id) +
                      " ORDER BY g.exam_time DESC";
    return query(sql);
}

crow::json::wvalue Database::getGrade(int id) {
    std::string sql = "SELECT g.*, c.course_name FROM grade g "
                      "JOIN course c ON g.course_id = c.id "
                      "WHERE g.id = " + std::to_string(id);
    return query(sql);
}

bool Database::addGrade(const crow::json::rvalue& grade) {
    double score = grade["score"].d();
    double grade_point = scoreToGradePoint(score);

    std::stringstream ss;
    ss << "INSERT INTO grade (user_id, course_id, score, grade_point, exam_time) VALUES ("
       << 1 << ", "
       << grade["course_id"].i() << ", "
       << score << ", "
       << grade_point << ", '"
       << grade["exam_time"].s() << "')";
    return execute(ss.str());
}

bool Database::updateGrade(int id, const crow::json::rvalue& grade) {
    double score = grade["score"].d();
    double grade_point = scoreToGradePoint(score);

    std::stringstream ss;
    ss << "UPDATE grade SET "
       << "score = " << score << ", "
       << "grade_point = " << grade_point << ", "
       << "exam_time = '" << grade["exam_time"].s() << "' "
       << "WHERE id = " << id;
    return execute(ss.str());
}

bool Database::deleteGrade(int id) {
    std::string sql = "DELETE FROM grade WHERE id = " + std::to_string(id);
    return execute(sql);
}

// GPA计算
crow::json::wvalue Database::calculateGPA(int user_id) {
    crow::json::wvalue result;

    std::string sql = "SELECT g.grade_point, c.credit FROM grade g "
                      "JOIN course c ON g.course_id = c.id "
                      "WHERE g.user_id = " + std::to_string(user_id);

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        result["error"] = sqlite3_errmsg(db);
        return result;
    }

    double total_grade_points = 0.0;
    double total_credits = 0.0;
    double total_score = 0.0;
    int count = 0;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        double grade_point = sqlite3_column_double(stmt, 0);
        double credit = sqlite3_column_double(stmt, 1);

        total_grade_points += grade_point * credit;
        total_credits += credit;
        count++;
    }
    sqlite3_finalize(stmt);

    // 计算平均分
    sql = "SELECT AVG(score) FROM grade WHERE user_id = " + std::to_string(user_id);
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            total_score = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    result["gpa"] = total_credits > 0 ? total_grade_points / total_credits : 0.0;
    result["total_credits"] = total_credits;
    result["average_score"] = total_score;
    result["course_count"] = count;

    return result;
}

// 经历相关实现
crow::json::wvalue Database::getExperiences(int user_id) {
    std::string sql = "SELECT * FROM experience WHERE user_id = " + std::to_string(user_id) +
                      " ORDER BY start_date DESC";
    return query(sql);
}

crow::json::wvalue Database::getExperience(int id) {
    std::string sql = "SELECT * FROM experience WHERE id = " + std::to_string(id);
    return query(sql);
}

bool Database::addExperience(const crow::json::rvalue& exp) {
    std::stringstream ss;
    ss << "INSERT INTO experience (user_id, exp_type, title, role, start_date, end_date, description, skills) VALUES ("
       << 1 << ", '"
       << exp["exp_type"].s() << "', '"
       << exp["title"].s() << "', '"
       << exp["role"].s() << "', '"
       << exp["start_date"].s() << "', '"
       << exp["end_date"].s() << "', '"
       << exp["description"].s() << "', '"
       << exp["skills"].s() << "')";
    return execute(ss.str());
}

bool Database::updateExperience(int id, const crow::json::rvalue& exp) {
    std::stringstream ss;
    ss << "UPDATE experience SET "
       << "exp_type = '" << exp["exp_type"].s() << "', "
       << "title = '" << exp["title"].s() << "', "
       << "role = '" << exp["role"].s() << "', "
       << "start_date = '" << exp["start_date"].s() << "', "
       << "end_date = '" << exp["end_date"].s() << "', "
       << "description = '" << exp["description"].s() << "', "
       << "skills = '" << exp["skills"].s() << "' "
       << "WHERE id = " << id;
    return execute(ss.str());
}

bool Database::deleteExperience(int id) {
    std::string sql = "DELETE FROM experience WHERE id = " + std::to_string(id);
    return execute(sql);
}

// 奖项相关实现
crow::json::wvalue Database::getAchievements(int user_id) {
    std::string sql = "SELECT * FROM achievement WHERE user_id = " + std::to_string(user_id) +
                      " ORDER BY date DESC";
    return query(sql);
}

crow::json::wvalue Database::getAchievement(int id) {
    std::string sql = "SELECT * FROM achievement WHERE id = " + std::to_string(id);
    return query(sql);
}

bool Database::addAchievement(const crow::json::rvalue& achievement) {
    std::stringstream ss;
    ss << "INSERT INTO achievement (user_id, title, category, level, date, description) VALUES ("
       << 1 << ", '"
       << achievement["title"].s() << "', '"
       << achievement["category"].s() << "', '"
       << achievement["level"].s() << "', '"
       << achievement["date"].s() << "', '"
       << achievement["description"].s() << "')";
    return execute(ss.str());
}

bool Database::updateAchievement(int id, const crow::json::rvalue& achievement) {
    std::stringstream ss;
    ss << "UPDATE achievement SET "
       << "title = '" << achievement["title"].s() << "', "
       << "category = '" << achievement["category"].s() << "', "
       << "level = '" << achievement["level"].s() << "', "
       << "date = '" << achievement["date"].s() << "', "
       << "description = '" << achievement["description"].s() << "' "
       << "WHERE id = " << id;
    return execute(ss.str());
}

bool Database::deleteAchievement(int id) {
    std::string sql = "DELETE FROM achievement WHERE id = " + std::to_string(id);
    return execute(sql);
}

// 报告相关实现
crow::json::wvalue Database::getReport(int user_id) {
    crow::json::wvalue report;

    // 获取用户信息
    std::string sql = "SELECT * FROM user WHERE id = " + std::to_string(user_id);
    report["user"] = query(sql);

    // 获取课程信息
    report["courses"] = getCourses(user_id);

    // 获取成绩和GPA
    report["grades"] = getGrades(user_id);
    report["gpa_info"] = calculateGPA(user_id);

    // 获取经历
    report["experiences"] = getExperiences(user_id);

    // 获取奖项
    report["achievements"] = getAchievements(user_id);

    return report;
}

// 分数转绩点工具函数
double Database::scoreToGradePoint(double score) {
    if (score >= 90) return 4.0;
    if (score >= 85) return 3.7;
    if (score >= 82) return 3.3;
    if (score >= 78) return 3.0;
    if (score >= 75) return 2.7;
    if (score >= 72) return 2.3;
    if (score >= 68) return 2.0;
    if (score >= 64) return 1.5;
    if (score >= 60) return 1.0;
    return 0.0;
}

