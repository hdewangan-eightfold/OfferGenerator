/**
 * @file offer_data.h
 * @brief Data structures for offer letter generation
 */

#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <nlohmann/json.hpp>

namespace OfferGen {

/**
 * @brief Field configuration for form fields
 */
struct FieldConfig {
    std::string name;
    std::string type;
    std::string label;
    bool required;
    
    // Convert to/from JSON
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(FieldConfig, name, type, label, required)
};

/**
 * @brief Template configuration
 */
struct TemplateConfig {
    std::string name;
    std::string description;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(TemplateConfig, name, description)
};

/**
 * @brief Offer request data
 */
struct OfferRequest {
    std::string candidate_name;
    std::string position;
    std::string company_name;
    std::string template_name;
    
    // Additional dynamic fields
    std::unordered_map<std::string, std::string> additional_fields;
    
    // Manual JSON conversion for dynamic fields
    static OfferRequest from_json(const nlohmann::json& j);
    nlohmann::json to_json() const;
};

/**
 * @brief Offer response metadata
 */
struct OfferMetadata {
    std::string candidate_name;
    std::string position;
    std::string company_name;
    std::string generated_at;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(OfferMetadata, candidate_name, position, company_name, generated_at)
};

/**
 * @brief Offer response data
 */
struct OfferResponse {
    std::string html;
    std::string template_name;
    std::unordered_map<std::string, std::string> variables;
    OfferMetadata metadata;
    
    nlohmann::json to_json() const;
};

/**
 * @brief API response wrapper
 */
template<typename T>
struct ApiResponse {
    bool success;
    std::string message;
    T data;
    std::string error;
    
    nlohmann::json to_json() const {
        nlohmann::json j;
        j["success"] = success;
        j["message"] = message;
        
        if (success) {
            if constexpr (std::is_same_v<T, nlohmann::json>) {
                j["data"] = data;
            } else {
                j["data"] = data.to_json();
            }
        } else {
            j["error"] = error;
        }
        
        return j;
    }
};

} // namespace OfferGen
