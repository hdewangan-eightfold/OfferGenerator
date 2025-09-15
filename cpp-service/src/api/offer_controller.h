/**
 * @file offer_controller.h
 * @brief REST API controller for offer letter generation
 */

#pragma once

#include <crow.h>
#include <memory>
#include "../service/offer_service.h"

namespace OfferGen {

/**
 * @brief Setup offer-related API routes
 * @param app Crow application instance
 * @param offer_service Offer service instance
 */
void setup_offer_routes(crow::SimpleApp& app, 
                       std::shared_ptr<OfferService> offer_service);

} // namespace OfferGen
