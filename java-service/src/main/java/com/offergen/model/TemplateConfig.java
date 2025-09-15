package com.offergen.model;

/**
 * Model representing a template configuration.
 */
public class TemplateConfig {

    private String name;
    private String description;

    // Default constructor for Jackson
    public TemplateConfig() {
    }

    public TemplateConfig(String name, String description) {
        this.name = name;
        this.description = description;
    }

    // Getters and setters
    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getDescription() {
        return description;
    }

    public void setDescription(String description) {
        this.description = description;
    }

    @Override
    public String toString() {
        return "TemplateConfig{" +
                "name='" + name + '\'' +
                ", description='" + description + '\'' +
                '}';
    }
}
