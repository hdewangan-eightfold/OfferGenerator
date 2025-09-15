/**
 * @file config_manager.h
 * @brief Configuration manager for loading and managing application settings
 */

#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "../model/offer_data.h"

namespace OfferGen {

/**
 * @brief Manages application configuration from JSON files
 */
class ConfigManager {
private:
    std::string config_path_;
    nlohmann::json config_;
    
    void load_config();
    
public:
    /**
     * @brief Constructor
     * @param config_path Path to configuration JSON file
     */
    explicit ConfigManager(const std::string& config_path);
    
    /**
     * @brief Get application configuration section
     * @return Application configuration JSON
     */
    nlohmann::json get_app_config() const;
    
    /**
     * @brief Get default form fields
     * @return Vector of default field configurations
     */
    std::vector<FieldConfig> get_default_fields() const;
    
    /**
     * @brief Get custom form fields
     * @return Vector of custom field configurations
     */
    std::vector<FieldConfig> get_custom_fields() const;
    
    /**
     * @brief Get all form fields (default + custom)
     * @return Vector of all field configurations
     */
    std::vector<FieldConfig> get_all_fields() const;
    
    /**
     * @brief Get available templates
     * @return Vector of template configurations
     */
    std::vector<TemplateConfig> get_available_templates() const;
    
    /**
     * @brief Get default template name
     * @return Default template filename
     */
    std::string get_default_template() const;
    
    /**
     * @brief Find field by name
     * @param field_name Name of the field to find
     * @return Field configuration if found, empty optional otherwise
     */
    std::optional<FieldConfig> get_field_by_name(const std::string& field_name) const;
    
    /**
     * @brief Add custom field (in-memory only)
     * @param field Field configuration to add
     */
    void add_custom_field(const FieldConfig& field);
    
    /**
     * @brief Remove custom field (in-memory only)
     * @param field_name Name of field to remove
     * @return true if field was removed, false if not found
     */
    bool remove_custom_field(const std::string& field_name);
    
    /**
     * @brief Validate form data against field configurations
     * @param form_data Form data to validate
     * @return Vector of validation error messages (empty if valid)
     */
    std::vector<std::string> validate_form_data(const nlohmann::json& form_data) const;
    
    /**
     * @brief Get template configuration by name
     * @param template_name Name of template
     * @return Template configuration if found
     */
    std::optional<TemplateConfig> get_template_by_name(const std::string& template_name) const;
};

} // namespace OfferGen
