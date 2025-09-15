package com.offergen.service;

import com.offergen.config.ConfigManager;
import com.offergen.model.FieldConfig;
import com.offergen.model.OfferRequest;
import com.offergen.model.OfferResponse;
import com.offergen.model.TemplateConfig;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Service;
import org.thymeleaf.TemplateEngine;
import org.thymeleaf.context.Context;
import org.thymeleaf.exceptions.TemplateInputException;

import java.text.DecimalFormat;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Optional;

/**
 * Service for generating offer letters from templates using Thymeleaf.
 * Handles template processing, variable substitution, and data validation.
 */
@Service
public class OfferService {

    private static final Logger logger = LoggerFactory.getLogger(OfferService.class);

    private final ConfigManager configManager;
    private final TemplateEngine templateEngine;
    private final DecimalFormat currencyFormat;

    public OfferService(ConfigManager configManager, TemplateEngine templateEngine) {
        this.configManager = configManager;
        this.templateEngine = templateEngine;
        this.currencyFormat = new DecimalFormat("#,###");
    }

    /**
     * Generate offer letter from request data.
     */
    public OfferResponse generateOffer(OfferRequest request) {
        logger.info("Generating offer for candidate: {}, position: {}",
                request.getCandidateName(), request.getPosition());

        // Validate form data
        Map<String, Object> formData = request.getAllFields();
        List<String> validationErrors = configManager.validateFormData(formData);
        if (!validationErrors.isEmpty()) {
            throw new IllegalArgumentException("Validation failed: " + String.join(", ", validationErrors));
        }

        // Determine template to use
        String templateName = request.getTemplateName();
        if (templateName == null || templateName.trim().isEmpty()) {
            templateName = configManager.getDefaultTemplate();
        }

        // Verify template exists
        if (!templateExists(templateName)) {
            List<String> availableTemplates = configManager.getAvailableTemplates().stream()
                    .map(TemplateConfig::getName)
                    .toList();
            throw new TemplateInputException(
                    "Template '" + templateName + "' not found. Available templates: " + availableTemplates);
        }

        // Process template variables
        Map<String, Object> templateVariables = prepareTemplateVariables(formData);

        // Render template
        try {
            Context context = new Context();
            context.setVariables(templateVariables);

            String html = templateEngine.process(templateName, context);

            // Create metadata
            OfferResponse.OfferMetadata metadata = new OfferResponse.OfferMetadata(
                    request.getCandidateName(),
                    request.getPosition(),
                    request.getCompanyName());

            logger.info("Successfully generated offer letter using template: {}", templateName);

            return new OfferResponse(html, templateName, templateVariables, metadata);

        } catch (Exception e) {
            logger.error("Template rendering failed for template: {} - {}", templateName, e.getMessage());
            throw new RuntimeException("Template rendering failed: " + e.getMessage(), e);
        }
    }

    /**
     * Generate template preview with sample data.
     */
    public OfferResponse generatePreview(String templateName) {
        logger.info("Generating preview for template: {}", templateName);

        if (templateName == null || templateName.trim().isEmpty()) {
            templateName = configManager.getDefaultTemplate();
        }

        if (!templateExists(templateName)) {
            throw new TemplateInputException("Template '" + templateName + "' not found");
        }

        // Generate sample data
        Map<String, Object> sampleData = generateSampleData();
        Map<String, Object> templateVariables = prepareTemplateVariables(sampleData);

        try {
            Context context = new Context();
            context.setVariables(templateVariables);

            String html = templateEngine.process(templateName, context);

            // Create sample metadata
            OfferResponse.OfferMetadata metadata = new OfferResponse.OfferMetadata(
                    "John Smith",
                    "Senior Software Engineer",
                    "TechCorp Inc.");

            logger.info("Successfully generated template preview: {}", templateName);

            return new OfferResponse(html, templateName, templateVariables, metadata);

        } catch (Exception e) {
            logger.error("Template preview generation failed for: {} - {}", templateName, e.getMessage());
            throw new RuntimeException("Template preview generation failed: " + e.getMessage(), e);
        }
    }

    /**
     * Get list of available templates.
     */
    public List<TemplateConfig> getAvailableTemplates() {
        return configManager.getAvailableTemplates();
    }

    /**
     * Check if template exists.
     */
    private boolean templateExists(String templateName) {
        try {
            // Try to process template with empty context to check if it exists
            Context context = new Context();
            templateEngine.process(templateName, context);
            return true;
        } catch (TemplateInputException e) {
            return false;
        } catch (Exception e) {
            // Template exists but has other issues (e.g., missing variables)
            return true;
        }
    }

    /**
     * Prepare template variables with proper formatting.
     */
    private Map<String, Object> prepareTemplateVariables(Map<String, Object> formData) {
        Map<String, Object> variables = new HashMap<>();
        List<FieldConfig> allFields = configManager.getAllFields();

        for (FieldConfig field : allFields) {
            String fieldName = field.getName();
            String fieldType = field.getType() != null ? field.getType() : "text";

            Object value = formData.get(fieldName);
            if (value != null && !value.toString().trim().isEmpty()) {
                // Type-specific processing
                switch (fieldType.toLowerCase()) {
                    case "number":
                        try {
                            double numericValue = Double.parseDouble(value.toString());
                            // Format numbers with commas for display
                            if (numericValue == Math.floor(numericValue)) {
                                variables.put(fieldName, currencyFormat.format((long) numericValue));
                            } else {
                                variables.put(fieldName, String.format("%,.2f", numericValue));
                            }
                        } catch (NumberFormatException e) {
                            variables.put(fieldName, value.toString().trim());
                        }
                        break;
                    default:
                        variables.put(fieldName, value.toString().trim());
                        break;
                }
            }
        }

        return variables;
    }

    /**
     * Generate sample data for template preview.
     */
    private Map<String, Object> generateSampleData() {
        Map<String, Object> sampleData = new HashMap<>();
        List<FieldConfig> allFields = configManager.getAllFields();

        // Sample values for common fields
        Map<String, String> sampleValues = Map.of(
                "candidateName", "John Smith",
                "position", "Senior Software Engineer",
                "salary", "120000",
                "startDate", "2024-01-15",
                "companyName", "TechCorp Inc.",
                "signingBonus", "10000",
                "reportingManager", "Jane Doe");

        for (FieldConfig field : allFields) {
            String fieldName = field.getName();
            String fieldType = field.getType() != null ? field.getType() : "text";

            if (sampleValues.containsKey(fieldName)) {
                sampleData.put(fieldName, sampleValues.get(fieldName));
            } else {
                // Generate generic sample based on type
                switch (fieldType.toLowerCase()) {
                    case "number":
                        sampleData.put(fieldName, "1000");
                        break;
                    case "date":
                        sampleData.put(fieldName, "2024-01-01");
                        break;
                    default:
                        sampleData.put(fieldName, "Sample " + field.getLabel());
                        break;
                }
            }
        }

        return sampleData;
    }

    /**
     * Get template description by name.
     */
    public String getTemplateDescription(String templateName) {
        Optional<TemplateConfig> template = configManager.getTemplateByName(templateName);
        return template.map(TemplateConfig::getDescription)
                .orElse("Template description not found");
    }
}
