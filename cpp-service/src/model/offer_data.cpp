/**
 * @file offer_data.cpp
 * @brief Implementation of data structures
 */

#include "offer_data.h"
#include <chrono>
#include <iomanip>
#include <sstream>

namespace OfferGen {

OfferRequest OfferRequest::from_json(const nlohmann::json& j) {
    OfferRequest req;
    
    // Extract required fields
    req.candidate_name = j.value("candidate_name", "");
    req.position = j.value("position", "");
    req.company_name = j.value("company_name", "");
    req.template_name = j.value("template_name", "");
    
    // Extract additional fields
    for (auto& [key, value] : j.items()) {
        if (key != "candidate_name" && key != "position" && 
            key != "company_name" && key != "template_name") {
            req.additional_fields[key] = value.get<std::string>();
        }
    }
    
    return req;
}

nlohmann::json OfferRequest::to_json() const {
    nlohmann::json j;
    
    j["candidate_name"] = candidate_name;
    j["position"] = position;
    j["company_name"] = company_name;
    
    if (!template_name.empty()) {
        j["template_name"] = template_name;
    }
    
    // Add additional fields
    for (const auto& [key, value] : additional_fields) {
        j[key] = value;
    }
    
    return j;
}

nlohmann::json OfferResponse::to_json() const {
    nlohmann::json j;
    
    j["html"] = html;
    j["template_name"] = template_name;
    j["variables"] = variables;
    j["metadata"] = metadata;
    
    return j;
}

} // namespace OfferGen
