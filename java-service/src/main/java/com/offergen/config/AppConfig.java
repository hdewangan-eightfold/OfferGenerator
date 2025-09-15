package com.offergen.config;

import com.fasterxml.jackson.annotation.JsonProperty;
import com.offergen.model.FieldConfig;
import com.offergen.model.TemplateConfig;

import java.util.List;
import java.util.Map;

/**
 * Configuration class representing the complete application configuration
 * loaded from app-config.json.
 */
public class AppConfig {

    private Map<String, Object> app;

    @JsonProperty("defaultFields")
    private List<FieldConfig> defaultFields;

    @JsonProperty("customFields")
    private List<FieldConfig> customFields;

    private TemplateConfiguration templates;

    // Default constructor
    public AppConfig() {
    }

    // Getters and setters
    public Map<String, Object> getApp() {
        return app;
    }

    public void setApp(Map<String, Object> app) {
        this.app = app;
    }

    public List<FieldConfig> getDefaultFields() {
        return defaultFields;
    }

    public void setDefaultFields(List<FieldConfig> defaultFields) {
        this.defaultFields = defaultFields;
    }

    public List<FieldConfig> getCustomFields() {
        return customFields;
    }

    public void setCustomFields(List<FieldConfig> customFields) {
        this.customFields = customFields;
    }

    public TemplateConfiguration getTemplates() {
        return templates;
    }

    public void setTemplates(TemplateConfiguration templates) {
        this.templates = templates;
    }

    /**
     * Template configuration section.
     */
    public static class TemplateConfiguration {

        @JsonProperty("defaultTemplate")
        private String defaultTemplate;

        @JsonProperty("availableTemplates")
        private List<TemplateConfig> availableTemplates;

        // Default constructor
        public TemplateConfiguration() {
        }

        // Getters and setters
        public String getDefaultTemplate() {
            return defaultTemplate;
        }

        public void setDefaultTemplate(String defaultTemplate) {
            this.defaultTemplate = defaultTemplate;
        }

        public List<TemplateConfig> getAvailableTemplates() {
            return availableTemplates;
        }

        public void setAvailableTemplates(List<TemplateConfig> availableTemplates) {
            this.availableTemplates = availableTemplates;
        }
    }
}
