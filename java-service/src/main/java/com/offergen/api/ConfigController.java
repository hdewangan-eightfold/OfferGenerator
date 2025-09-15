package com.offergen.api;

import com.offergen.config.ConfigManager;
import com.offergen.model.FieldConfig;
import com.offergen.model.TemplateConfig;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import jakarta.validation.Valid;
import java.util.Arrays;
import java.util.List;
import java.util.Map;

/**
 * REST API controller for configuration management endpoints.
 */
@RestController
@RequestMapping("/api/config")
public class ConfigController {

    private static final Logger logger = LoggerFactory.getLogger(ConfigController.class);
    private static final List<String> VALID_FIELD_TYPES = Arrays.asList("text", "number", "date");

    private final ConfigManager configManager;

    public ConfigController(ConfigManager configManager) {
        this.configManager = configManager;
    }

    /**
     * Get all form fields (default + custom).
     */
    @GetMapping("/fields")
    public ResponseEntity<Map<String, Object>> getFields() {
        try {
            List<FieldConfig> defaultFields = configManager.getDefaultFields();
            List<FieldConfig> customFields = configManager.getCustomFields();
            List<FieldConfig> allFields = configManager.getAllFields();

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", Map.of(
                            "defaultFields", defaultFields,
                            "customFields", customFields,
                            "allFields", allFields),
                    "message", "Fields retrieved successfully"));

        } catch (Exception e) {
            logger.error("Error retrieving fields", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Add a new custom field.
     */
    @PostMapping("/fields")
    public ResponseEntity<Map<String, Object>> addCustomField(@Valid @RequestBody FieldConfig fieldConfig) {
        try {
            logger.info("Adding custom field: {} ({})", fieldConfig.getName(), fieldConfig.getType());

            // Additional validation
            if (!VALID_FIELD_TYPES.contains(fieldConfig.getType().toLowerCase())) {
                return ResponseEntity.badRequest().body(Map.of(
                        "success", false,
                        "error", "Invalid field type. Must be one of: " + String.join(", ", VALID_FIELD_TYPES)));
            }

            configManager.addCustomField(fieldConfig);

            return ResponseEntity.status(HttpStatus.CREATED).body(Map.of(
                    "success", true,
                    "data", fieldConfig,
                    "message", "Custom field added successfully"));

        } catch (IllegalArgumentException e) {
            logger.warn("Validation error adding custom field: {}", e.getMessage());
            return ResponseEntity.badRequest().body(Map.of(
                    "success", false,
                    "error", e.getMessage()));

        } catch (Exception e) {
            logger.error("Error adding custom field", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Remove a custom field.
     */
    @DeleteMapping("/fields/{fieldName}")
    public ResponseEntity<Map<String, Object>> removeCustomField(@PathVariable String fieldName) {
        try {
            logger.info("Removing custom field: {}", fieldName);

            // Check if field exists
            if (configManager.getFieldByName(fieldName).isEmpty()) {
                return ResponseEntity.status(HttpStatus.NOT_FOUND).body(Map.of(
                        "success", false,
                        "error", "Field '" + fieldName + "' not found"));
            }

            boolean removed = configManager.removeCustomField(fieldName);
            if (!removed) {
                return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                        "success", false,
                        "error", "Failed to remove field '" + fieldName + "'"));
            }

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "message", "Custom field '" + fieldName + "' removed successfully"));

        } catch (IllegalArgumentException e) {
            logger.warn("Cannot remove field: {}", e.getMessage());
            return ResponseEntity.status(HttpStatus.FORBIDDEN).body(Map.of(
                    "success", false,
                    "error", e.getMessage()));

        } catch (Exception e) {
            logger.error("Error removing custom field: " + fieldName, e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Get application configuration.
     */
    @GetMapping("/app")
    public ResponseEntity<Map<String, Object>> getAppConfig() {
        try {
            Map<String, Object> appConfig = configManager.getAppConfig();
            List<TemplateConfig> templates = configManager.getAvailableTemplates();
            String defaultTemplate = configManager.getDefaultTemplate();

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", Map.of(
                            "app", appConfig,
                            "templates", Map.of(
                                    "defaultTemplate", defaultTemplate,
                                    "availableTemplates", templates)),
                    "message", "Application configuration retrieved successfully"));

        } catch (Exception e) {
            logger.error("Error retrieving app configuration", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }

    /**
     * Validate form data against field configurations.
     */
    @PostMapping("/validate")
    public ResponseEntity<Map<String, Object>> validateFormData(@RequestBody Map<String, Object> formData) {
        try {
            logger.debug("Validating form data with {} fields", formData.size());

            List<String> validationErrors = configManager.validateFormData(formData);
            boolean isValid = validationErrors.isEmpty();

            return ResponseEntity.ok(Map.of(
                    "success", true,
                    "data", Map.of(
                            "valid", isValid,
                            "errors", validationErrors),
                    "message", "Form validation completed"));

        } catch (Exception e) {
            logger.error("Error validating form data", e);
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(Map.of(
                    "success", false,
                    "error", "Internal server error: " + e.getMessage()));
        }
    }
}
