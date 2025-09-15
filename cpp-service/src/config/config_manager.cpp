/**
 * @file config_manager.cpp
 * @brief Implementation of configuration manager
 */

#include "config_manager.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <optional>

namespace OfferGen {

ConfigManager::ConfigManager(const std::string& config_path) 
    : config_path_(config_path) {
    load_config();
}

void ConfigManager::load_config() {
    std::ifstream file(config_path_);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open config file: " + config_path_);
    }
    
    try {
        file >> config_;
        
        std::cout << "✅ Configuration loaded successfully from: " << config_path_ << std::endl;
        
        // Log configuration summary
        auto all_fields = get_all_fields();
        auto templates = get_available_templates();
        std::cout << "📋 Loaded " << all_fields.size() << " fields (" 
                  << get_default_fields().size() << " default, " 
                  << get_custom_fields().size() << " custom) and " 
                  << templates.size() << " templates" << std::endl;
        
    } catch (const nlohmann::json::exception& e) {
        throw std::runtime_error("Invalid JSON in config file: " + std::string(e.what()));
    }
}

nlohmann::json ConfigManager::get_app_config() const {
    return config_.value("app", nlohmann::json::object());
}

std::vector<FieldConfig> ConfigManager::get_default_fields() const {
    std::vector<FieldConfig> fields;
    
    if (config_.contains("default_fields") && config_["default_fields"].is_array()) {
        for (const auto& field_json : config_["default_fields"]) {
            try {
                FieldConfig field;
                field.name = field_json.value("name", "");
                field.type = field_json.value("type", "text");
                field.label = field_json.value("label", "");
                field.required = field_json.value("required", false);
                fields.push_back(field);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid field configuration: " << e.what() << std::endl;
            }
        }
    }
    
    return fields;
}

std::vector<FieldConfig> ConfigManager::get_custom_fields() const {
    std::vector<FieldConfig> fields;
    
    if (config_.contains("custom_fields") && config_["custom_fields"].is_array()) {
        for (const auto& field_json : config_["custom_fields"]) {
            try {
                FieldConfig field;
                field.name = field_json.value("name", "");
                field.type = field_json.value("type", "text");
                field.label = field_json.value("label", "");
                field.required = field_json.value("required", false);
                fields.push_back(field);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid custom field configuration: " << e.what() << std::endl;
            }
        }
    }
    
    return fields;
}

std::vector<FieldConfig> ConfigManager::get_all_fields() const {
    auto default_fields = get_default_fields();
    auto custom_fields = get_custom_fields();
    
    default_fields.insert(default_fields.end(), custom_fields.begin(), custom_fields.end());
    return default_fields;
}

std::vector<TemplateConfig> ConfigManager::get_available_templates() const {
    std::vector<TemplateConfig> templates;
    
    if (config_.contains("templates") && 
        config_["templates"].contains("available_templates") &&
        config_["templates"]["available_templates"].is_array()) {
        
        for (const auto& template_json : config_["templates"]["available_templates"]) {
            try {
                TemplateConfig tmpl;
                tmpl.name = template_json.value("name", "");
                tmpl.description = template_json.value("description", "");
                templates.push_back(tmpl);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid template configuration: " << e.what() << std::endl;
            }
        }
    }
    
    return templates;
}

std::string ConfigManager::get_default_template() const {
    if (config_.contains("templates") && 
        config_["templates"].contains("default_template")) {
        return config_["templates"]["default_template"];
    }
    return "standard_offer.html";
}

std::optional<FieldConfig> ConfigManager::get_field_by_name(const std::string& field_name) const {
    auto all_fields = get_all_fields();
    
    auto it = std::find_if(all_fields.begin(), all_fields.end(),
        [&field_name](const FieldConfig& field) {
            return field.name == field_name;
        });
    
    if (it != all_fields.end()) {
        return *it;
    }
    
    return std::nullopt;
}

void ConfigManager::add_custom_field(const FieldConfig& field) {
    if (field.name.empty()) {
        throw std::invalid_argument("Field name cannot be empty");
    }
    
    // Check if field already exists
    if (get_field_by_name(field.name).has_value()) {
        throw std::invalid_argument("Field with name '" + field.name + "' already exists");
    }
    
    // Check if it's a default field
    auto default_fields = get_default_fields();
    auto it = std::find_if(default_fields.begin(), default_fields.end(),
        [&field](const FieldConfig& df) {
            return df.name == field.name;
        });
    
    if (it != default_fields.end()) {
        throw std::invalid_argument("Cannot add custom field with same name as default field: " + field.name);
    }
    
    // Add to custom fields in memory
    if (!config_.contains("custom_fields")) {
        config_["custom_fields"] = nlohmann::json::array();
    }
    
    nlohmann::json field_json;
    field_json["name"] = field.name;
    field_json["type"] = field.type;
    field_json["label"] = field.label;
    field_json["required"] = field.required;
    
    config_["custom_fields"].push_back(field_json);
    
    std::cout << "➕ Added custom field: " << field.name << " (" << field.type << ")" << std::endl;
}

bool ConfigManager::remove_custom_field(const std::string& field_name) {
    if (field_name.empty()) {
        return false;
    }
    
    // Check if it's a default field (cannot remove)
    auto default_fields = get_default_fields();
    auto it = std::find_if(default_fields.begin(), default_fields.end(),
        [&field_name](const FieldConfig& field) {
            return field.name == field_name;
        });
    
    if (it != default_fields.end()) {
        throw std::invalid_argument("Cannot remove default field: " + field_name);
    }
    
    // Remove from custom fields
    if (!config_.contains("custom_fields") || !config_["custom_fields"].is_array()) {
        return false;
    }
    
    auto& custom_fields = config_["custom_fields"];
    auto original_size = custom_fields.size();
    
    custom_fields.erase(
        std::remove_if(custom_fields.begin(), custom_fields.end(),
            [&field_name](const nlohmann::json& field_json) {
                return field_json.value("name", "") == field_name;
            }),
        custom_fields.end()
    );
    
    bool removed = custom_fields.size() < original_size;
    if (removed) {
        std::cout << "➖ Removed custom field: " << field_name << std::endl;
    }
    
    return removed;
}

std::vector<std::string> ConfigManager::validate_form_data(const nlohmann::json& form_data) const {
    std::vector<std::string> errors;
    auto all_fields = get_all_fields();
    
    for (const auto& field : all_fields) {
        const std::string& field_name = field.name;
        const std::string& field_label = field.label.empty() ? field.name : field.label;
        const std::string& field_type = field.type;
        bool is_required = field.required;
        
        auto value_it = form_data.find(field_name);
        
        // Check required fields
        if (is_required && (value_it == form_data.end() || 
                           value_it->is_null() || 
                           (value_it->is_string() && value_it->get<std::string>().empty()))) {
            errors.push_back(field_label + " is required");
            continue;
        }
        
        // Skip validation for empty optional fields
        if (value_it == form_data.end() || value_it->is_null() ||
            (value_it->is_string() && value_it->get<std::string>().empty())) {
            continue;
        }
        
        // Type-specific validation
        if (field_type == "number") {
            if (!value_it->is_number() && !value_it->is_string()) {
                errors.push_back(field_label + " must be a valid number");
            } else if (value_it->is_string()) {
                try {
                    std::stod(value_it->get<std::string>());
                } catch (const std::exception&) {
                    errors.push_back(field_label + " must be a valid number");
                }
            }
        } else if (field_type == "date") {
            if (!value_it->is_string() || value_it->get<std::string>().length() < 8) {
                errors.push_back(field_label + " must be a valid date");
            }
        }
        // "text" type requires no additional validation
    }
    
    return errors;
}

std::optional<TemplateConfig> ConfigManager::get_template_by_name(const std::string& template_name) const {
    auto templates = get_available_templates();
    
    auto it = std::find_if(templates.begin(), templates.end(),
        [&template_name](const TemplateConfig& tmpl) {
            return tmpl.name == template_name;
        });
    
    if (it != templates.end()) {
        return *it;
    }
    
    return std::nullopt;
}

} // namespace OfferGen
