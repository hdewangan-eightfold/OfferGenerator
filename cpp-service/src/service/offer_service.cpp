/**
 * @file offer_service.cpp
 * @brief Implementation of offer generation service
 */

#include "offer_service.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <algorithm>

namespace OfferGen {

OfferService::OfferService(std::shared_ptr<ConfigManager> config_manager,
                         std::shared_ptr<TemplateService> template_service)
    : config_manager_(config_manager), template_service_(template_service) {
    
    std::cout << "🎯 Offer service initialized" << std::endl;
}

OfferResponse OfferService::generate_offer(const OfferRequest& request) {
    std::cout << "🔄 Generating offer for candidate: " << request.candidate_name 
              << ", position: " << request.position << std::endl;
    
    // Prepare form data JSON
    nlohmann::json form_data = request.to_json();
    
    // Validate form data
    auto validation_errors = config_manager_->validate_form_data(form_data);
    if (!validation_errors.empty()) {
        std::string error_msg = "Validation failed: ";
        for (size_t i = 0; i < validation_errors.size(); ++i) {
            error_msg += validation_errors[i];
            if (i < validation_errors.size() - 1) {
                error_msg += ", ";
            }
        }
        throw std::invalid_argument(error_msg);
    }
    
    // Determine template to use
    std::string template_name = request.template_name;
    if (template_name.empty()) {
        template_name = config_manager_->get_default_template();
    }
    
    // Verify template exists
    if (!template_service_->template_exists(template_name)) {
        auto available_templates = config_manager_->get_available_templates();
        std::string available_names;
        for (size_t i = 0; i < available_templates.size(); ++i) {
            available_names += available_templates[i].name;
            if (i < available_templates.size() - 1) {
                available_names += ", ";
            }
        }
        throw std::runtime_error("Template '" + template_name + "' not found. Available templates: " + available_names);
    }
    
    // Process template variables
    auto template_variables = prepare_template_variables(form_data);
    
    // Convert to Inja JSON
    inja::json context;
    for (const auto& [key, value] : template_variables) {
        context[key] = value;
    }
    
    try {
        // Render template
        std::string html = template_service_->render_template(template_name, context);
        
        // Create metadata
        OfferMetadata metadata;
        metadata.candidate_name = request.candidate_name;
        metadata.position = request.position;
        metadata.company_name = request.company_name;
        metadata.generated_at = get_current_timestamp();
        
        // Create response
        OfferResponse response;
        response.html = html;
        response.template_name = template_name;
        response.variables = template_variables;
        response.metadata = metadata;
        
        std::cout << "✅ Successfully generated offer letter using template: " << template_name << std::endl;
        
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Template rendering failed for template: " << template_name 
                  << " - " << e.what() << std::endl;
        throw std::runtime_error("Template rendering failed: " + std::string(e.what()));
    }
}

OfferResponse OfferService::generate_preview(const std::string& template_name) {
    std::string tmpl_name = template_name;
    if (tmpl_name.empty()) {
        tmpl_name = config_manager_->get_default_template();
    }
    
    std::cout << "🔍 Generating preview for template: " << tmpl_name << std::endl;
    
    if (!template_service_->template_exists(tmpl_name)) {
        throw std::runtime_error("Template '" + tmpl_name + "' not found");
    }
    
    // Generate sample data
    auto sample_data = generate_sample_data();
    auto template_variables = prepare_template_variables(sample_data);
    
    // Convert to Inja JSON
    inja::json context;
    for (const auto& [key, value] : template_variables) {
        context[key] = value;
    }
    
    try {
        std::string html = template_service_->render_template(tmpl_name, context);
        
        // Create sample metadata
        OfferMetadata metadata;
        metadata.candidate_name = "John Smith";
        metadata.position = "Senior Software Engineer";
        metadata.company_name = "TechCorp Inc.";
        metadata.generated_at = get_current_timestamp();
        
        OfferResponse response;
        response.html = html;
        response.template_name = tmpl_name;
        response.variables = template_variables;
        response.metadata = metadata;
        
        std::cout << "✅ Successfully generated template preview: " << tmpl_name << std::endl;
        
        return response;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Template preview generation failed for: " << tmpl_name 
                  << " - " << e.what() << std::endl;
        throw std::runtime_error("Template preview generation failed: " + std::string(e.what()));
    }
}

std::vector<TemplateConfig> OfferService::get_available_templates() {
    return config_manager_->get_available_templates();
}

std::string OfferService::get_template_description(const std::string& template_name) {
    auto template_config = config_manager_->get_template_by_name(template_name);
    if (template_config.has_value()) {
        return template_config->description;
    }
    return "Template description not found";
}

std::unordered_map<std::string, std::string> OfferService::prepare_template_variables(const nlohmann::json& form_data) {
    std::unordered_map<std::string, std::string> variables;
    auto all_fields = config_manager_->get_all_fields();
    
    for (const auto& field : all_fields) {
        const std::string& field_name = field.name;
        const std::string& field_type = field.type;
        
        auto it = form_data.find(field_name);
        if (it != form_data.end() && !it->is_null()) {
            std::string value_str;
            
            if (it->is_string()) {
                value_str = it->get<std::string>();
            } else if (it->is_number()) {
                if (field_type == "number") {
                    double num_value = it->get<double>();
                    value_str = format_number(num_value);
                } else {
                    value_str = std::to_string(it->get<double>());
                }
            } else {
                value_str = it->dump();
            }
            
            if (!value_str.empty()) {
                // Trim whitespace
                value_str.erase(0, value_str.find_first_not_of(" \t\n\r"));
                value_str.erase(value_str.find_last_not_of(" \t\n\r") + 1);
                
                if (!value_str.empty()) {
                    variables[field_name] = value_str;
                }
            }
        }
    }
    
    return variables;
}

nlohmann::json OfferService::generate_sample_data() {
    nlohmann::json sample_data;
    auto all_fields = config_manager_->get_all_fields();
    
    // Sample values for common fields
    std::unordered_map<std::string, std::string> sample_values = {
        {"candidate_name", "John Smith"},
        {"position", "Senior Software Engineer"},
        {"salary", "120000"},
        {"start_date", "2024-01-15"},
        {"company_name", "TechCorp Inc."},
        {"signing_bonus", "10000"},
        {"reporting_manager", "Jane Doe"}
    };
    
    for (const auto& field : all_fields) {
        const std::string& field_name = field.name;
        const std::string& field_type = field.type;
        
        if (sample_values.find(field_name) != sample_values.end()) {
            sample_data[field_name] = sample_values[field_name];
        } else {
            // Generate generic sample based on type
            if (field_type == "number") {
                sample_data[field_name] = "1000";
            } else if (field_type == "date") {
                sample_data[field_name] = "2024-01-01";
            } else {
                sample_data[field_name] = "Sample " + field.label;
            }
        }
    }
    
    return sample_data;
}

std::string OfferService::get_current_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::ostringstream oss;
    oss << std::put_time(std::gmtime(&time_t), "%Y-%m-%dT%H:%M:%SZ");
    return oss.str();
}

std::string OfferService::format_number(double value) {
    std::ostringstream oss;
    oss.imbue(std::locale(""));  // Use system locale for number formatting
    
    if (value == std::floor(value)) {
        // Integer value
        oss << std::fixed << std::setprecision(0) << value;
    } else {
        // Decimal value
        oss << std::fixed << std::setprecision(2) << value;
    }
    
    std::string result = oss.str();
    
    // Simple comma insertion for thousands (basic implementation)
    // This is a simplified version - in production, use proper locale formatting
    if (result.length() > 3 && result.find('.') == std::string::npos) {
        for (int i = result.length() - 3; i > 0; i -= 3) {
            result.insert(i, ",");
        }
    }
    
    return result;
}

} // namespace OfferGen
