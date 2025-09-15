package com.offergen.config;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.offergen.model.FieldConfig;
import com.offergen.model.TemplateConfig;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.core.io.Resource;
import org.springframework.stereotype.Component;

import jakarta.annotation.PostConstruct;
import java.io.IOException;
import java.io.InputStream;
import java.util.*;
import java.util.stream.Collectors;
import java.util.stream.Stream;

/**
 * Configuration manager for loading and managing application configuration
 * from JSON files. Handles dynamic field management and template configuration.
 */
@Component
public class ConfigManager {

    private static final Logger logger = LoggerFactory.getLogger(ConfigManager.class);

    @Value("${app.config.path:classpath:data/app-config.json}")
    private Resource configResource;

    private final ObjectMapper objectMapper;
    private AppConfig appConfig;

    public ConfigManager(ObjectMapper objectMapper) {
        this.objectMapper = objectMapper;
    }

    @PostConstruct
    public void loadConfiguration() {
        try {
            logger.info("Loading configuration from: {}", configResource.getDescription());

            try (InputStream inputStream = configResource.getInputStream()) {
                appConfig = objectMapper.readValue(inputStream, AppConfig.class);
                logger.info("Configuration loaded successfully");

                // Log configuration summary
                int totalFields = getAllFields().size();
                int templateCount = getAvailableTemplates().size();
                logger.info("Loaded {} fields ({} default, {} custom) and {} templates",
                        totalFields, getDefaultFields().size(), getCustomFields().size(), templateCount);
            }
        } catch (IOException e) {
            logger.error("Failed to load configuration: {}", e.getMessage());
            throw new RuntimeException("Configuration loading failed", e);
        }
    }

    /**
     * Get application configuration section.
     */
    public Map<String, Object> getAppConfig() {
        return appConfig.getApp();
    }

    /**
     * Get list of default form fields.
     */
    public List<FieldConfig> getDefaultFields() {
        return appConfig.getDefaultFields() != null ? appConfig.getDefaultFields() : Collections.emptyList();
    }

    /**
     * Get list of custom form fields.
     */
    public List<FieldConfig> getCustomFields() {
        return appConfig.getCustomFields() != null ? appConfig.getCustomFields() : new ArrayList<>();
    }

    /**
     * Get all form fields (default + custom).
     */
    public List<FieldConfig> getAllFields() {
        return Stream.concat(getDefaultFields().stream(), getCustomFields().stream())
                .collect(Collectors.toList());
    }

    /**
     * Get available templates.
     */
    public List<TemplateConfig> getAvailableTemplates() {
        if (appConfig.getTemplates() != null && appConfig.getTemplates().getAvailableTemplates() != null) {
            return appConfig.getTemplates().getAvailableTemplates();
        }
        return Collections.emptyList();
    }

    /**
     * Get default template name.
     */
    public String getDefaultTemplate() {
        if (appConfig.getTemplates() != null) {
            return appConfig.getTemplates().getDefaultTemplate();
        }
        return "standard-offer.html";
    }

    /**
     * Find field configuration by name.
     */
    public Optional<FieldConfig> getFieldByName(String fieldName) {
        return getAllFields().stream()
                .filter(field -> Objects.equals(field.getName(), fieldName))
                .findFirst();
    }

    /**
     * Add a custom field to configuration.
     * Note: This only adds to memory, not persisted to file in this implementation.
     */
    public void addCustomField(FieldConfig fieldConfig) {
        if (fieldConfig == null || fieldConfig.getName() == null || fieldConfig.getName().trim().isEmpty()) {
            throw new IllegalArgumentException("Field configuration and name are required");
        }

        // Check if field already exists
        if (getFieldByName(fieldConfig.getName()).isPresent()) {
            throw new IllegalArgumentException("Field with name '" + fieldConfig.getName() + "' already exists");
        }

        // Check if it's a default field (cannot add duplicates)
        boolean isDefaultField = getDefaultFields().stream()
                .anyMatch(field -> Objects.equals(field.getName(), fieldConfig.getName()));
        if (isDefaultField) {
            throw new IllegalArgumentException(
                    "Cannot add custom field with same name as default field: " + fieldConfig.getName());
        }

        getCustomFields().add(fieldConfig);
        logger.info("Added custom field: {} ({})", fieldConfig.getName(), fieldConfig.getType());
    }

    /**
     * Remove a custom field from configuration.
     * Note: Cannot remove default fields.
     */
    public boolean removeCustomField(String fieldName) {
        if (fieldName == null || fieldName.trim().isEmpty()) {
            return false;
        }

        // Check if it's a default field (cannot remove)
        boolean isDefaultField = getDefaultFields().stream()
                .anyMatch(field -> Objects.equals(field.getName(), fieldName));
        if (isDefaultField) {
            throw new IllegalArgumentException("Cannot remove default field: " + fieldName);
        }

        boolean removed = getCustomFields().removeIf(field -> Objects.equals(field.getName(), fieldName));
        if (removed) {
            logger.info("Removed custom field: {}", fieldName);
        }
        return removed;
    }

    /**
     * Validate form data against field configurations.
     */
    public List<String> validateFormData(Map<String, Object> formData) {
        List<String> errors = new ArrayList<>();

        for (FieldConfig field : getAllFields()) {
            String fieldName = field.getName();
            String fieldLabel = field.getLabel() != null ? field.getLabel() : fieldName;
            String fieldType = field.getType() != null ? field.getType() : "text";
            boolean isRequired = field.isRequired();

            Object value = formData.get(fieldName);

            // Check required fields
            if (isRequired && (value == null || value.toString().trim().isEmpty())) {
                errors.add(fieldLabel + " is required");
                continue;
            }

            // Skip validation for empty optional fields
            if (value == null || value.toString().trim().isEmpty()) {
                continue;
            }

            // Type-specific validation
            String valueStr = value.toString().trim();
            switch (fieldType.toLowerCase()) {
                case "number":
                    try {
                        Double.parseDouble(valueStr);
                    } catch (NumberFormatException e) {
                        errors.add(fieldLabel + " must be a valid number");
                    }
                    break;
                case "date":
                    // Basic date validation (could be enhanced with proper date parsing)
                    if (valueStr.length() < 8) {
                        errors.add(fieldLabel + " must be a valid date");
                    }
                    break;
                // "text" type requires no additional validation
            }
        }

        return errors;
    }

    /**
     * Get template configuration by name.
     */
    public Optional<TemplateConfig> getTemplateByName(String templateName) {
        return getAvailableTemplates().stream()
                .filter(template -> Objects.equals(template.getName(), templateName))
                .findFirst();
    }
}
