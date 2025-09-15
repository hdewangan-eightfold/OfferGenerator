package com.offergen.controller;

import com.offergen.config.ConfigManager;
import com.offergen.model.FieldConfig;
import com.offergen.model.OfferRequest;
import com.offergen.model.OfferResponse;
import com.offergen.model.TemplateConfig;
import com.offergen.service.OfferService;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.servlet.mvc.support.RedirectAttributes;

import java.util.List;
import java.util.Map;

/**
 * Web controller for handling form-based interactions.
 * Provides the main web interface for offer letter generation.
 */
@Controller
public class WebController {

    private static final Logger logger = LoggerFactory.getLogger(WebController.class);

    private final ConfigManager configManager;
    private final OfferService offerService;

    public WebController(ConfigManager configManager, OfferService offerService) {
        this.configManager = configManager;
        this.offerService = offerService;
    }

    /**
     * Main page with offer generation form.
     */
    @GetMapping("/")
    public String index(Model model) {
        try {
            // Get configuration data
            Map<String, Object> appConfig = configManager.getAppConfig();
            List<FieldConfig> allFields = configManager.getAllFields();
            List<TemplateConfig> availableTemplates = configManager.getAvailableTemplates();
            String defaultTemplate = configManager.getDefaultTemplate();

            // Add data to model
            model.addAttribute("appConfig", appConfig);
            model.addAttribute("allFields", allFields);
            model.addAttribute("availableTemplates", availableTemplates);
            model.addAttribute("defaultTemplate", defaultTemplate);
            model.addAttribute("formData", Map.of()); // Empty form data for new form

            return "form";

        } catch (Exception e) {
            logger.error("Error loading main page", e);
            model.addAttribute("error", "Application error: " + e.getMessage());
            return "error";
        }
    }

    /**
     * Handle form submission for offer generation.
     */
    @PostMapping("/")
    public String handleFormSubmission(
            @RequestParam Map<String, String> formParams,
            Model model,
            RedirectAttributes redirectAttributes) {

        try {
            String action = formParams.remove("action");
            String templateName = formParams.remove("templateName");

            // Get configuration data for re-rendering form if needed
            Map<String, Object> appConfig = configManager.getAppConfig();
            List<FieldConfig> allFields = configManager.getAllFields();
            List<TemplateConfig> availableTemplates = configManager.getAvailableTemplates();
            String defaultTemplate = configManager.getDefaultTemplate();

            model.addAttribute("appConfig", appConfig);
            model.addAttribute("allFields", allFields);
            model.addAttribute("availableTemplates", availableTemplates);
            model.addAttribute("defaultTemplate", defaultTemplate);
            model.addAttribute("formData", formParams);

            if ("preview".equals(action)) {
                // Generate template preview
                try {
                    OfferResponse preview = offerService
                            .generatePreview(templateName != null ? templateName : defaultTemplate);
                    model.addAttribute("generatedOffer", preview);
                    model.addAttribute("success", "Template preview generated successfully!");
                    return "form";

                } catch (Exception e) {
                    logger.warn("Preview generation failed", e);
                    model.addAttribute("error", "Preview generation failed: " + e.getMessage());
                    return "form";
                }

            } else if ("generate".equals(action)) {
                // Generate actual offer letter
                try {
                    // Create offer request
                    OfferRequest request = new OfferRequest();
                    request.setCandidateName(formParams.get("candidateName"));
                    request.setPosition(formParams.get("position"));
                    request.setCompanyName(formParams.get("companyName"));
                    request.setTemplateName(templateName);

                    // Add all other form parameters as additional properties
                    for (Map.Entry<String, String> entry : formParams.entrySet()) {
                        if (!entry.getKey().equals("candidateName") &&
                                !entry.getKey().equals("position") &&
                                !entry.getKey().equals("companyName")) {
                            request.setAdditionalProperty(entry.getKey(), entry.getValue());
                        }
                    }

                    // Generate offer
                    OfferResponse result = offerService.generateOffer(request);

                    model.addAttribute("generatedOffer", result);
                    model.addAttribute("success", "Offer letter generated successfully!");
                    model.addAttribute("formData", Map.of()); // Clear form after successful generation
                    return "form";

                } catch (Exception e) {
                    logger.warn("Offer generation failed", e);
                    model.addAttribute("error", "Offer generation failed: " + e.getMessage());
                    return "form";
                }

            } else {
                model.addAttribute("error", "Invalid action specified");
                return "form";
            }

        } catch (Exception e) {
            logger.error("Error processing form submission", e);
            model.addAttribute("error", "Form processing error: " + e.getMessage());
            return "error";
        }
    }
}
