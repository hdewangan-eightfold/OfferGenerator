/**
 * @file config_controller.h
 * @brief REST API controller for configuration management
 */

#pragma once

#include <crow.h>
#include <memory>
#include "../config/config_manager.h"

namespace OfferGen {

/**
 * @brief Setup configuration-related API routes
 * @param app Crow application instance
 * @param config_manager Configuration manager instance
 */
void setup_config_routes(crow::SimpleApp& app, 
                        std::shared_ptr<ConfigManager> config_manager);

} // namespace OfferGen
