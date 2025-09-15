/**
 * @file template_service.cpp
 * @brief Implementation of template service
 */

#include "template_service.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace OfferGen {

TemplateService::TemplateService(const std::string& templates_dir) 
    : templates_dir_(templates_dir) {
    
    // Configure Inja environment
    env_.set_trim_blocks(true);
    env_.set_lstrip_blocks(true);
    
    std::cout << "🎨 Template service initialized with directory: " << templates_dir_ << std::endl;
}

std::string TemplateService::render_template(const std::string& template_name, const inja::json& context) {
    std::string template_path = templates_dir_ + "/" + template_name;
    
    if (!template_exists(template_name)) {
        throw std::runtime_error("Template not found: " + template_name);
    }
    
    try {
        // Read template file
        std::ifstream file(template_path);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open template file: " + template_path);
        }
        
        std::string template_content((std::istreambuf_iterator<char>(file)),
                                   std::istreambuf_iterator<char>());
        
        // Render template with context
        return env_.render(template_content, context);
        
    } catch (const inja::InjaError& e) {
        throw std::runtime_error("Template rendering error in " + template_name + ": " + e.what());
    } catch (const std::exception& e) {
        throw std::runtime_error("Error rendering template " + template_name + ": " + e.what());
    }
}

bool TemplateService::template_exists(const std::string& template_name) const {
    std::string template_path = templates_dir_ + "/" + template_name;
    return std::filesystem::exists(template_path) && std::filesystem::is_regular_file(template_path);
}

TemplateService::ValidationResult TemplateService::validate_template(const std::string& template_content) const {
    ValidationResult result;
    result.valid = true;
    result.message = "Template syntax is valid";
    
    try {
        // Try to parse template
        env_.parse(template_content);
        
        // Try to render with empty context to check for variable issues
        inja::json empty_context = inja::json::object();
        env_.render(template_content, empty_context);
        
    } catch (const inja::InjaError& e) {
        result.valid = false;
        result.message = "Template syntax error";
        result.errors.push_back(e.what());
    } catch (const std::exception& e) {
        result.valid = false;
        result.message = "Template validation error";
        result.errors.push_back(e.what());
    }
    
    return result;
}

} // namespace OfferGen
