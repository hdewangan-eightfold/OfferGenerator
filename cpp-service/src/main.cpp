/**
 * @file main.cpp
 * @brief Main entry point for the C++ Offer Letter Generator service
 * 
 * This service provides a web interface and REST API for generating
 * offer letters using Crow web framework and Inja template engine.
 */

#include <crow.h>
#include <inja/inja.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <memory>

#include "config/config_manager.h"
#include "service/offer_service.h"
#include "service/template_service.h"
#include "api/offer_controller.h"
#include "api/config_controller.h"

using json = nlohmann::json;

/**
 * Print startup banner
 */
void print_banner() {
    std::cout << "============================================================\n";
    std::cout << "🎯 Offer Letter Generator - C++ Service\n";  
    std::cout << "============================================================\n";
}

/**
 * Print startup information
 */
void print_startup_info(int port) {
    std::cout << "🌐 Web Interface: http://localhost:" << port << "\n";
    std::cout << "🔧 API Documentation: http://localhost:" << port << "/api/docs\n";
    std::cout << "❤️  Health Check: http://localhost:" << port << "/health\n";
    std::cout << "============================================================\n";
    std::cout << "Press Ctrl+C to stop the server\n\n";
}

/**
 * Setup static file serving
 */
void setup_static_routes(crow::SimpleApp& app) {
    // Serve static files (CSS, JS, images)
    CROW_ROUTE(app, "/static/<path>").methods("GET"_method)
    ([](const std::string& path) {
        std::string file_path = "static/" + path;
        std::ifstream file(file_path);
        
        if (!file.is_open()) {
            return crow::response(404, "File not found");
        }
        
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        
        // Set appropriate content type
        std::string content_type = "text/plain";
        if (path.ends_with(".css")) {
            content_type = "text/css";
        } else if (path.ends_with(".js")) {
            content_type = "application/javascript";
        } else if (path.ends_with(".png")) {
            content_type = "image/png";
        } else if (path.ends_with(".jpg") || path.ends_with(".jpeg")) {
            content_type = "image/jpeg";
        }
        
        return crow::response(200, content_type, content);
    });
}

/**
 * Setup web interface routes
 */
void setup_web_routes(crow::SimpleApp& app, 
                     std::shared_ptr<OfferGen::ConfigManager> config_manager,
                     std::shared_ptr<OfferGen::OfferService> offer_service,
                     std::shared_ptr<OfferGen::TemplateService> template_service) {
    
    // Main page with form
    CROW_ROUTE(app, "/").methods("GET"_method)
    ([=](const crow::request& req) {
        try {
            // Get configuration data
            auto app_config = config_manager->get_app_config();
            auto all_fields = config_manager->get_all_fields();
            auto available_templates = config_manager->get_available_templates();
            auto default_template = config_manager->get_default_template();
            
            // Prepare template context
            inja::json context;
            context["app_config"] = app_config;
            context["all_fields"] = all_fields;
            context["available_templates"] = available_templates;
            context["default_template"] = default_template;
            context["form_data"] = inja::json::object();
            
            // Render form template
            std::string html = template_service->render_template("form.html", context);
            return crow::response(200, "text/html", html);
            
        } catch (const std::exception& e) {
            std::cerr << "Error serving main page: " << e.what() << std::endl;
            return crow::response(500, "text/plain", "Internal server error");
        }
    });
    
    // Handle form submission
    CROW_ROUTE(app, "/").methods("POST"_method)
    ([=](const crow::request& req) {
        try {
            // Parse form data (simplified - in production, use proper form parser)
            std::string body = req.body;
            // For now, redirect to API - in full implementation, parse form data
            
            return crow::response(302, "", "", {{"Location", "/"}});
            
        } catch (const std::exception& e) {
            std::cerr << "Error handling form submission: " << e.what() << std::endl;
            return crow::response(500, "text/plain", "Internal server error");
        }
    });
}

/**
 * Main application entry point
 */
int main() {
    try {
        print_banner();
        
        // Initialize services
        auto config_manager = std::make_shared<OfferGen::ConfigManager>("data/app_config.json");
        auto template_service = std::make_shared<OfferGen::TemplateService>("templates/");
        auto offer_service = std::make_shared<OfferGen::OfferService>(config_manager, template_service);
        
        // Create Crow application
        crow::SimpleApp app;
        
        // Enable CORS for development
        app.get_middleware<crow::CORSHandler>();
        
        // Health check endpoint
        CROW_ROUTE(app, "/health").methods("GET"_method)
        ([=]() {
            json health_data = {
                {"status", "healthy"},
                {"service", "offer-letter-generator"},
                {"version", "1.0.0"},
                {"framework", "Crow"},
                {"template_engine", "Inja"}
            };
            return crow::response(200, "application/json", health_data.dump(2));
        });
        
        // API documentation endpoint
        CROW_ROUTE(app, "/api/docs").methods("GET"_method)
        ([]() {
            json docs = {
                {"title", "Offer Letter Generator API"},
                {"version", "1.0.0"},
                {"description", "REST API for generating offer letters using C++, Crow, and Inja"},
                {"endpoints", {
                    {"POST /api/generate-offer", {
                        {"description", "Generate offer letter from form data"},
                        {"body", {
                            {"candidate_name", "string (required)"},
                            {"position", "string (required)"},
                            {"salary", "number (required)"},
                            {"start_date", "string (required)"},
                            {"company_name", "string (required)"},
                            {"template_name", "string (optional)"}
                        }}
                    }},
                    {"GET /api/templates", {
                        {"description", "Get list of available templates"}
                    }},
                    {"GET /api/config/fields", {
                        {"description", "Get all form field configurations"}
                    }}
                }}
            };
            return crow::response(200, "application/json", docs.dump(2));
        });
        
        // Setup routes
        setup_static_routes(app);
        setup_web_routes(app, config_manager, offer_service, template_service);
        
        // Setup API routes
        OfferGen::setup_offer_routes(app, offer_service);
        OfferGen::setup_config_routes(app, config_manager);
        
        // Get port from configuration
        int port = 18080;  // Default C++ service port
        try {
            auto app_config = config_manager->get_app_config();
            if (app_config.contains("port")) {
                port = app_config["port"];
            }
        } catch (...) {
            // Use default port if config loading fails
        }
        
        print_startup_info(port);
        
        // Start the server
        app.port(port).multithreaded().run();
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Failed to start server: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
