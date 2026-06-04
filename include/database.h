#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include <vector>
#include <memory>

#define ASIO_STANDALONE
#define ASIO_DISABLE_SSL
#undef CROW_ENABLE_SSL
#include "crow_all.h"

class Database {
private:
    sqlite3* db;
    std::string db_path;

public:
    Database(const std::string& path);
    ~Database();

    bool init();
    bool execute(const std::string& sql);
    crow::json::wvalue query(const std::string& sql);

    // 课程相关
    crow::json::wvalue getCourses(int user_id);
    crow::json::wvalue getCourse(int id);
    bool addCourse(const crow::json::rvalue& course);
    bool updateCourse(int id, const crow::json::rvalue& course);
    bool deleteCourse(int id);

    // 成绩相关
    crow::json::wvalue getGrades(int user_id);
    crow::json::wvalue getGrade(int id);
    bool addGrade(const crow::json::rvalue& grade);
    bool updateGrade(int id, const crow::json::rvalue& grade);
    bool deleteGrade(int id);
    crow::json::wvalue calculateGPA(int user_id);

    // 经历相关
    crow::json::wvalue getExperiences(int user_id);
    crow::json::wvalue getExperience(int id);
    bool addExperience(const crow::json::rvalue& exp);
    bool updateExperience(int id, const crow::json::rvalue& exp);
    bool deleteExperience(int id);

    // 奖项相关
    crow::json::wvalue getAchievements(int user_id);
    crow::json::wvalue getAchievement(int id);
    bool addAchievement(const crow::json::rvalue& achievement);
    bool updateAchievement(int id, const crow::json::rvalue& achievement);
    bool deleteAchievement(int id);

    // 报告相关
    crow::json::wvalue getReport(int user_id);

    // 工具函数
    double scoreToGradePoint(double score);
};

#endif
