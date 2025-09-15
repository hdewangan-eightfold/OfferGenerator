package com.offergen.api;

import com.offergen.config.ConfigManager;
import com.offergen.model.OfferRequest;
import com.offergen.model.OfferResponse;
import com.offergen.model.TemplateConfig;
import com.offergen.service.OfferService;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import org.thymeleaf.exceptions.TemplateInputException;

import jakarta.validation.Valid;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * REST API controller for offer letter generation endpoints.
 */
@RestController
@RequestMapping("/api")
public class OfferController {

    private static final Logger logger = LoggerFactory.getLogger(OfferController.class);

    private final OfferService offerService;
    private final ConfigManager configManager;

    public OfferController(OfferService offerService, ConfigManager configManager) {
        this.offerService = offerService;
        this.configManager = configManager;
    }

    /**
     * Generate offer letter from form data.
     */
    @PostMapping("/generate-offer")
    public ResponseEntity<Map<String, Object>> generateOffer(@Valid @RequestBody OfferRequest request) {
        try {
            logger.info("Received offer generation request for candidate: {}", request.getCandidateName());

            OfferResponse result = offerService.generateOffer(request);

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", result,
                    "message", "Offer letter generated successfully"));

        } catch (IllegalArgumentException e) {
            logger.warn("Validation error in offer generation: {}", e.getMessage());
            return ResponseEntity.badRequest().body(Map.of(
                    "success", false,
                    "error", e.getMessage()));

        } catch (TemplateInputException e) {
            logger.warn("Template not found: {}", e.getMessage());
            return ResponseEntity.status(HttpStatus.NOT_FOUND).body(Map.of(
                    "success", false,
                    "error", e.getMessage()));

        } catch (Exception e) {
            logger.error("Internal error during offer generation", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Get list of available templates.
     */
    @GetMapping("/templates")
    public ResponseEntity<Map<String, Object>> getTemplates() {
        try {
            List<TemplateConfig> templates = offerService.getAvailableTemplates();
            String defaultTemplate = configManager.getDefaultTemplate();

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", Map.of(
                            "templates", templates,
                            "defaultTemplate", defaultTemplate),
                    "message", "Templates retrieved successfully"));

        } catch (Exception e) {
            logger.error("Error retrieving templates", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Get template preview with sample data.
     */
    @GetMapping("/templates/{templateName}/preview")
    public ResponseEntity<Map<String, Object>> getTemplatePreview(@PathVariable String templateName) {
        try {
            logger.info("Generating template preview for: {}", templateName);

            OfferResponse preview = offerService.generatePreview(templateName);

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", preview,
                    "message", "Template preview generated successfully"));

        } catch (TemplateInputException e) {
            logger.warn("Template not found for preview: {}", templateName);
            return ResponseEntity.status(HttpStatus.NOT_FOUND).body(Map.of(
                    "success", false,
                    "error", e.getMessage()));

        } catch (Exception e) {
            logger.error("Error generating template preview for: " + templateName, e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * API documentation endpoint.
     */
    @GetMapping("/docs")
    public ResponseEntity<Map<String, Object>> getApiDocs() {
        Map<String, Object> docs = new HashMap<>();
        docs.put("title", "Offer Letter Generator API");
        docs.put("version", "1.0.0");
        docs.put("description", "REST API for generating offer letters from templates using Spring Boot and Thymeleaf");

        Map<String, Object> endpoints = new HashMap<>();

        endpoints.put("POST /api/generate-offer", Map.of(
                "description", "Generate offer letter from form data",
                "body", Map.of(
                        "candidateName", "string (required)",
                        "position", "string (required)",
                        "salary", "number (required)",
                        "startDate", "string (required)",
                        "companyName", "string (required)",
                        "templateName", "string (optional)")));

        endpoints.put("GET /api/templates", Map.of(
                "description", "Get list of available templates"));

        endpoints.put("GET /api/templates/{name}/preview", Map.of(
                "description", "Get template preview with sample data"));

        endpoints.put("GET /api/config/fields", Map.of(
                "description", "Get all form field configurations"));

        endpoints.put("POST /api/config/fields", Map.of(
                "description", "Add custom form field",
                "body", Map.of(
                        "name", "string (required)",
                        "type", "string (required): text|number|date",
                        "label", "string (required)",
                        "required", "boolean (required)")));

        docs.put("endpoints", endpoints);

        return ResponseEntity.ok(docs);
    }
}
