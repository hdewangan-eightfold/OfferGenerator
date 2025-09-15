/**
 * @file offer_service.h
 * @brief Offer generation service
 */

#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "../config/config_manager.h"
#include "../model/offer_data.h"
#include "template_service.h"

namespace OfferGen {

/**
 * @brief Service for generating offer letters from templates
 */
class OfferService {
private:
    std::shared_ptr<ConfigManager> config_manager_;
    std::shared_ptr<TemplateService> template_service_;
    
    /**
     * @brief Prepare template variables with proper formatting
     * @param form_data Raw form data
     * @return Processed template variables
     */
    std::unordered_map<std::string, std::string> prepare_template_variables(const nlohmann::json& form_data);
    
    /**
     * @brief Generate sample data for template preview
     * @return Sample data JSON
     */
    nlohmann::json generate_sample_data();
    
    /**
     * @brief Get current timestamp as string
     * @return Current timestamp in ISO format
     */
    std::string get_current_timestamp();
    
    /**
     * @brief Format number with commas for display
     * @param value Number to format
     * @return Formatted string
     */
    std::string format_number(double value);
    
public:
    /**
     * @brief Constructor
     * @param config_manager Configuration manager instance
     * @param template_service Template service instance
     */
    OfferService(std::shared_ptr<ConfigManager> config_manager,
                std::shared_ptr<TemplateService> template_service);
    
    /**
     * @brief Generate offer letter from request data
     * @param request Offer request data
     * @return Offer response with rendered HTML
     */
    OfferResponse generate_offer(const OfferRequest& request);
    
    /**
     * @brief Generate template preview with sample data
     * @param template_name Name of template to preview
     * @return Offer response with preview HTML
     */
    OfferResponse generate_preview(const std::string& template_name = "");
    
    /**
     * @brief Get list of available templates
     * @return Vector of template configurations
     */
    std::vector<TemplateConfig> get_available_templates();
    
    /**
     * @brief Get template description by name
     * @param template_name Name of template
     * @return Template description
     */
    std::string get_template_description(const std::string& template_name);
};

} // namespace OfferGen
