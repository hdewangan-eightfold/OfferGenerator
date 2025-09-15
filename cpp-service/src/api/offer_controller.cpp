/**
 * @file offer_controller.cpp
 * @brief Implementation of offer API controller
 */

#include "offer_controller.h"
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace OfferGen {

void setup_offer_routes(crow::SimpleApp& app, 
                       std::shared_ptr<OfferService> offer_service) {
    
    // Generate offer letter from form data
    CROW_ROUTE(app, "/api/generate-offer").methods("POST"_method)
    ([offer_service](const crow::request& req) -> crow::response {
        try {
            std::cout << "📝 Received offer generation request" << std::endl;
            
            // Parse JSON request body
            if (req.get_header_value("content-type").find("application/json") == std::string::npos) {
                json error_response = {
                    {"success", false},
                    {"error", "Request must contain JSON data"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            json request_data;
            try {
                request_data = json::parse(req.body);
            } catch (const json::exception& e) {
                json error_response = {
                    {"success", false},
                    {"error", "Invalid JSON in request body"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            if (request_data.empty()) {
                json error_response = {
                    {"success", false},
                    {"error", "Request body cannot be empty"}
                };
                return crow::response(400, "application/json", error_response.dump(2));
            }
            
            // Create offer request
            OfferRequest offer_request = OfferRequest::from_json(request_data);
            
            // Generate offer
            OfferResponse result = offer_service->generate_offer(offer_request);
            
            json success_response = {
                {"success", true},
                {"data", result.to_json()},
                {"message", "Offer letter generated successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::invalid_argument& e) {
            std::cerr << "⚠️  Validation error in offer generation: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", e.what()}
            };
            return crow::response(400, "application/json", error_response.dump(2));
            
        } catch (const std::runtime_error& e) {
            std::string error_msg = e.what();
            if (error_msg.find("not found") != std::string::npos) {
                std::cerr << "⚠️  Template not found: " << e.what() << std::endl;
                json error_response = {
                    {"success", false},
                    {"error", e.what()}
                };
                return crow::response(404, "application/json", error_response.dump(2));
            } else {
                std::cerr << "❌ Runtime error during offer generation: " << e.what() << std::endl;
                json error_response = {
                    {"success", false},
                    {"error", std::string("Internal server error: ") + e.what()}
                };
                return crow::response(500, "application/json", error_response.dump(2));
            }
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Internal error during offer generation: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Get list of available templates
    CROW_ROUTE(app, "/api/templates").methods("GET"_method)
    ([offer_service]() -> crow::response {
        try {
            std::cout << "📋 Retrieving available templates" << std::endl;
            
            auto templates = offer_service->get_available_templates();
            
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
                    {"templates", templates_json}
                }},
                {"message", "Templates retrieved successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error retrieving templates: " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    // Get template preview with sample data
    CROW_ROUTE(app, "/api/templates/<string>/preview").methods("GET"_method)
    ([offer_service](const std::string& template_name) -> crow::response {
        try {
            std::cout << "🔍 Generating template preview for: " << template_name << std::endl;
            
            OfferResponse preview = offer_service->generate_preview(template_name);
            
            json success_response = {
                {"success", true},
                {"data", preview.to_json()},
                {"message", "Template preview generated successfully"}
            };
            
            return crow::response(200, "application/json", success_response.dump(2));
            
        } catch (const std::runtime_error& e) {
            std::string error_msg = e.what();
            if (error_msg.find("not found") != std::string::npos) {
                std::cerr << "⚠️  Template not found for preview: " << template_name << std::endl;
                json error_response = {
                    {"success", false},
                    {"error", e.what()}
                };
                return crow::response(404, "application/json", error_response.dump(2));
            } else {
                std::cerr << "❌ Error generating template preview for: " << template_name 
                         << " - " << e.what() << std::endl;
                json error_response = {
                    {"success", false},
                    {"error", std::string("Internal server error: ") + e.what()}
                };
                return crow::response(500, "application/json", error_response.dump(2));
            }
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error generating template preview for: " << template_name 
                     << " - " << e.what() << std::endl;
            json error_response = {
                {"success", false},
                {"error", std::string("Internal server error: ") + e.what()}
            };
            return crow::response(500, "application/json", error_response.dump(2));
        }
    });
    
    std::cout << "🔗 Offer API routes registered" << std::endl;
}

} // namespace OfferGen
