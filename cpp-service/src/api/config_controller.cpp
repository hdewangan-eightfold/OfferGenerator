/**
 * @file config_controller.cpp
 * @brief Implementation of configuration API controller
 */

#include "config_controller.h"
#include <iostream>
#include <nlohmann/json.hpp>
#include <algorithm>

using json = nlohmann::json;

namespace OfferGen {

void setup_config_routes(crow::SimpleApp& app, 
                        std::shared_ptr<ConfigManager> config_manager) {
    
    // Get all form fields (default + custom)
    CROW_ROUTE(app, "/api/config/fields").methods("GET"_method)
    ([config_manager]() -> crow::response {
        try {
            std::cout << "📋 Retrieving form fields configuration" << std::endl;
            
            auto default_fields = config_manager->get_default_fields();
            auto custom_fields = config_manager->get_custom_fields();
            auto all_fields = config_manager->get_all_fields();
            
            json default_fields_json = json::array();
            for (const auto& field : default_fields) {
                json field_json;
                field_json["name"] = field.name;
                field_json["type"] = field.type;
                field_json["label"] = field.label;
                field_json["required"] = field.required;
                default_fields_json.push_back(field_json);
            }
            
            json custom_fields_json = json::array();
            for (const auto& field : custom_fields) {
                json field_json;
                field_json["name"] = field.name;
                field_json["type"] = field.type;
                field_json["label"] = field.label;
                field_json["required"] = field.required;
                custom_fields_json.push_back(field_json);
            }
            
            json all_fields_json = json::array();
            for (const auto& field : all_fields) {
                json field_json;
                field_json["name"] = field.name;
                field_json["type"] = field.type;
                field_json["label"] = field.label;
                field_json["required"] = field.required;
                all_fields_json.push_back(field_json);
            }
            
            json success_response = {
                {"success", true},
                {"data", {
                    {"default_fields", default_fields_json},
                    {"custom_fields", custom_fields_json},
                    {"all_fields", all_fields_json}
                }},
                {"message", "Fields retrieved successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error retrieving fields: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Add a new custom field
    CROW_ROUTE(app, "/api/config/fields").methods("POST"_method)
    ([config_manager](const crow::request& req) -> crow::response {
        try {
            std::cout << "➕ Adding custom field" << std::endl;
            
            // Parse JSON request body
            if (req.get_header_value("content-type").find("application/json") == std::string::npos) {
                json error_response = {
                    {"success", false},
                    {"error", "Request must contain JSON data"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            json field_config;
            try {
                field_config = json::parse(req.body);
            } catch (const json::exception& e) {
                json error_response = {
                    {"success", false},
                    {"error", "Invalid JSON in request body"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            if (field_config.empty()) {
                json error_response = {
                    {"success", false},
                    {"error", "Request body cannot be empty"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            // Validate required fields
            std::vector<std::string> required_fields = {"name", "type", "label", "required"};
            std::vector<std::string> missing_fields;
            
            for (const auto& field : required_fields) {
                if (!field_config.contains(field)) {
                    missing_fields.push_back(field);
                }
            }
            
            if (!missing_fields.empty()) {
                std::string error_msg = "Missing required fields: ";
                for (size_t i = 0; i < missing_fields.size(); ++i) {
                    error_msg += missing_fields[i];
                    if (i < missing_fields.size() - 1) {
                        error_msg += ", ";
                    }
                }
                
                json error_response = {
                    {"success", false},
                    {"error", error_msg}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            // Validate field type
            std::vector<std::string> valid_types = {"text", "number", "date"};
            std::string field_type = field_config["type"];
            if (std::find(valid_types.begin(), valid_types.end(), field_type) == valid_types.end()) {
                std::string error_msg = "Invalid field type. Must be one of: ";
                for (size_t i = 0; i < valid_types.size(); ++i) {
                    error_msg += valid_types[i];
                    if (i < valid_types.size() - 1) {
                        error_msg += ", ";
                    }
                }
                
                json error_response = {
                    {"success", false},
                    {"error", error_msg}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            // Create FieldConfig
            FieldConfig field;
            field.name = field_config["name"];
            field.type = field_config["type"];
            field.label = field_config["label"];
            field.required = field_config["required"];
            
            // Check if field already exists
            if (config_manager->get_field_by_name(field.name).has_value()) {
                json error_response = {
                    {"success", false},
                    {"error", "Field with name '" + field.name + "' already exists"}
                };
                return crow::response(409, "application/json", error_response.dump(2));
            }
            
            // Add custom field
            config_manager->add_custom_field(field);
            
            json field_response;
            field_response["name"] = field.name;
            field_response["type"] = field.type;
            field_response["label"] = field.label;
            field_response["required"] = field.required;
            
            json success_response = {
                {"success", true},
                {"data", field_response},
                {"message", "Custom field added successfully"}
            };
            
            return crow::response(201, "application/json", success_response.dump(2));
            
        } catch (const std::invalid_argument& e) {
            std::cerr << "⚠️  Validation error adding custom field: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", e.what()}
            };
            return crow::response(400, "application/json", error_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error adding custom field: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Remove a custom field
    CROW_ROUTE(app, "/api/config/fields/<string>").methods("DELETE"_method)
    ([config_manager](const std::string& field_name) -> crow::response {
        try {
            std::cout << "➖ Removing custom field: " << field_name << std::endl;
            
            // Check if field exists
            if (!config_manager->get_field_by_name(field_name).has_value()) {
                json error_response = {
                    {"success", false},
                    {"error", "Field '" + field_name + "' not found"}
                };
                return crow::response(404, "application/json", error_response.dump(2));
            }
            
            bool removed = config_manager->remove_custom_field(field_name);
            if (!removed) {
                json error_response = {
                    {"success", false},
                    {"error", "Failed to remove field '" + field_name + "'"}
                };
                return crow::response(500, "application/json", error_response.dump(2));
            }
            
            json success_response = {
                {"success", true},
                {"message", "Custom field '" + field_name + "' removed successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::invalid_argument& e) {
            std::cerr << "⚠️  Cannot remove field: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", e.what()}
            };
            return crow::response(403, "application/json", error_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error removing custom field: " << field_name 
                     << " - " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Get application configuration
    CROW_ROUTE(app, "/api/config/app").methods("GET"_method)
    ([config_manager]() -> crow::response {
        try {
            std::cout << "⚙️  Retrieving application configuration" << std::endl;
            
            auto app_config = config_manager->get_app_config();
            auto templates = config_manager->get_available_templates();
            auto default_template = config_manager->get_default_template();
            
            json templates_json = json::array();
            for (const auto& tmpl : templates) {
                json template_json;
                template_json["name"] = tmpl.name;
                template_json["description"] = tmpl.description;
                templates_json.push_back(template_json);
            }
            
            json success_response = {
                {"success", true},
                {"data", {
                    {"app", app_config},
                    {"templates", {
                        {"default_template", default_template},
                        {"available_templates", templates_json}
                    }}
                }},
                {"message", "Application configuration retrieved successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error retrieving app configuration: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Validate form data against field configurations
    CROW_ROUTE(app, "/api/config/validate").methods("POST"_method)
    ([config_manager](const crow::request& req) -> crow::response {
        try {
            std::cout << "🔍 Validating form data" << std::endl;
            
            // Parse JSON request body
            if (req.get_header_value("content-type").find("application/json") == std::string::npos) {
                json error_response = {
                    {"success", false},
                    {"error", "Request must contain JSON data"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            json form_data;
            try {
                form_data = json::parse(req.body);
            } catch (const json::exception& e) {
                json error_response = {
                    {"success", false},
                    {"error", "Invalid JSON in request body"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            auto validation_errors = config_manager->validate_form_data(form_data);
            bool is_valid = validation_errors.empty();
            
            json success_response = {
                {"success", true},
                {"data", {
                    {"valid", is_valid},
                    {"errors", validation_errors}
                }},
                {"message", "Form validation completed"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error validating form data: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    std::cout << "🔗 Configuration API routes registered" << std::endl;
}

} // namespace OfferGen
