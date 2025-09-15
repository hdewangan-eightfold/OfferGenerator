/**
 * @file template_service.h
 * @brief Template service for rendering Inja templates
 */

#pragma once

#include <string>
#include <inja/inja.hpp>
#include <nlohmann/json.hpp>

namespace OfferGen {

/**
 * @brief Service for managing and rendering Inja templates
 */
class TemplateService {
private:
    std::string templates_dir_;
    inja::Environment env_;
    
public:
    /**
     * @brief Constructor
     * @param templates_dir Directory containing template files
     */
    explicit TemplateService(const std::string& templates_dir);
    
    /**
     * @brief Render template with given context
     * @param template_name Name of template file
     * @param context JSON context for template variables
     * @return Rendered HTML string
     */
    std::string render_template(const std::string& template_name, const inja::json& context);
    
    /**
     * @brief Check if template exists
     * @param template_name Name of template file
     * @return true if template exists, false otherwise
     */
    bool template_exists(const std::string& template_name) const;
    
    /**
     * @brief Validate template syntax
     * @param template_content Template content to validate
     * @return Validation result with errors if any
     */
    struct ValidationResult {
        bool valid;
        std::string message;
        std::vector<std::string> errors;
    };
    
    ValidationResult validate_template(const std::string& template_content) const;
};

} // namespace OfferGen
