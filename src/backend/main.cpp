#define ASIO_STANDALONE
#define ASIO_DISABLE_SSL
#undef CROW_ENABLE_SSL
#include "crow_all.h"
#include "database.h"
#include <iostream>

int main() {
    crow::SimpleApp app;
    Database db("pdp_system.db");

    if (!db.init()) {
        std::cerr << "数据库初始化失败" << std::endl;
        return 1;
    }

    std::cout << "数据库初始化成功" << std::endl;
    app.loglevel(crow::LogLevel::Info);

    const int DEFAULT_USER_ID = 1;

    // CORS辅助函数
    auto add_cors = [](crow::response&& res) {
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.add_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
        return std::move(res);
    };

    // OPTIONS预检请求处理
    CROW_ROUTE(app, "/api/<path>").methods("OPTIONS"_method)
    ([&](std::string path) {
        return add_cors(crow::response(200));
    });

    CROW_ROUTE(app, "/api/courses").methods("GET"_method)
    ([&](const crow::request& req) {
        auto result = db.getCourses(DEFAULT_USER_ID);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/courses/<int>").methods("GET"_method)
    ([&](int id) {
        auto result = db.getCourse(id);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/courses").methods("POST"_method)
    ([&](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.addCourse(body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "课程添加成功" : "课程添加失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/courses/<int>").methods("PUT"_method)
    ([&](const crow::request& req, int id) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.updateCourse(id, body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "课程更新成功" : "课程更新失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/courses/<int>").methods("DELETE"_method)
    ([&](int id) {
        bool success = db.deleteCourse(id);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "课程删除成功" : "课程删除失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/grades").methods("GET"_method)
    ([&](const crow::request& req) {
        auto result = db.getGrades(DEFAULT_USER_ID);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/grades/<int>").methods("GET"_method)
    ([&](int id) {
        auto result = db.getGrade(id);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/grades/gpa").methods("GET"_method)
    ([&](const crow::request& req) {
        auto result = db.calculateGPA(DEFAULT_USER_ID);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/grades").methods("POST"_method)
    ([&](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.addGrade(body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "成绩添加成功" : "成绩添加失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/grades/<int>").methods("PUT"_method)
    ([&](const crow::request& req, int id) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.updateGrade(id, body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "成绩更新成功" : "成绩更新失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/grades/<int>").methods("DELETE"_method)
    ([&](int id) {
        bool success = db.deleteGrade(id);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "成绩删除成功" : "成绩删除失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/experiences").methods("GET"_method)
    ([&](const crow::request& req) {
        auto result = db.getExperiences(DEFAULT_USER_ID);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/experiences/<int>").methods("GET"_method)
    ([&](int id) {
        auto result = db.getExperience(id);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/experiences").methods("POST"_method)
    ([&](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.addExperience(body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "经历添加成功" : "经历添加失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/experiences/<int>").methods("PUT"_method)
    ([&](const crow::request& req, int id) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.updateExperience(id, body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "经历更新成功" : "经历更新失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/experiences/<int>").methods("DELETE"_method)
    ([&](int id) {
        bool success = db.deleteExperience(id);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "经历删除成功" : "经历删除失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/achievements").methods("GET"_method)
    ([&](const crow::request& req) {
        auto result = db.getAchievements(DEFAULT_USER_ID);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/achievements/<int>").methods("GET"_method)
    ([&](int id) {
        auto result = db.getAchievement(id);
        return add_cors(crow::response(result));
    });

    CROW_ROUTE(app, "/api/achievements").methods("POST"_method)
    ([&](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.addAchievement(body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "奖项添加成功" : "奖项添加失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/achievements/<int>").methods("PUT"_method)
    ([&](const crow::request& req, int id) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return add_cors(crow::response(400, "Invalid JSON"));
        }
        bool success = db.updateAchievement(id, body);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "奖项更新成功" : "奖项更新失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/achievements/<int>").methods("DELETE"_method)
    ([&](int id) {
        bool success = db.deleteAchievement(id);
        crow::json::wvalue response;
        response["success"] = success;
        response["message"] = success ? "奖项删除成功" : "奖项删除失败";
        return add_cors(crow::response(response));
    });

    CROW_ROUTE(app, "/api/report").methods("GET"_method)
    ([&](const crow::request& req) {
        auto report = db.getReport(DEFAULT_USER_ID);
        return add_cors(crow::response(report));
    });

    // 静态文件服务 - 首页
    CROW_ROUTE(app, "/")
    ([]() {
        std::ifstream file("frontend/index.html");
        if (!file.is_open()) {
            return crow::response(404, "File not found");
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        auto page = crow::response(buffer.str());
        page.add_header("Content-Type", "text/html");
        return page;
    });

    // 静态文件服务 - 通用路由
    CROW_ROUTE(app, "/<path>")
    ([](std::string path) {
        std::string file_path = "frontend/" + path;
        std::ifstream file(file_path);
        if (!file.is_open()) {
            return crow::response(404, "File not found");
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        auto page = crow::response(buffer.str());

        // 设置Content-Type
        if (path.find(".html") != std::string::npos) {
            page.add_header("Content-Type", "text/html");
        } else if (path.find(".css") != std::string::npos) {
            page.add_header("Content-Type", "text/css");
        } else if (path.find(".js") != std::string::npos) {
            page.add_header("Content-Type", "application/javascript");
        }
        return page;
    });

    std::cout << "服务器启动在 http://localhost:8080" << std::endl;
    app.port(8080).multithreaded().run();
    return 0;
}
