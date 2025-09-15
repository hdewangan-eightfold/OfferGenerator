package com.offergen.model;

import com.fasterxml.jackson.annotation.JsonProperty;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;

/**
 * Model representing a form field configuration.
 * Used for both default and custom fields in the offer generation form.
 */
public class FieldConfig {

    @NotBlank(message = "Field name is required")
    private String name;

    @NotBlank(message = "Field type is required")
    private String type;

    @NotBlank(message = "Field label is required")
    private String label;

    @NotNull(message = "Required flag must be specified")
    private Boolean required;

    // Default constructor for Jackson
    public FieldConfig() {
    }

    public FieldConfig(String name, String type, String label, Boolean required) {
        this.name = name;
        this.type = type;
        this.label = label;
        this.required = required;
    }

    // Getters and setters
    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getType() {
        return type;
    }

    public void setType(String type) {
        this.type = type;
    }

    public String getLabel() {
        return label;
    }

    public void setLabel(String label) {
        this.label = label;
    }

    public Boolean getRequired() {
        return required;
    }

    @JsonProperty("required")
    public void setRequired(Boolean required) {
        this.required = required;
    }

    // Helper methods
    public boolean isRequired() {
        return required != null && required;
    }

    @Override
    public String toString() {
        return "FieldConfig{" +
                "name='" + name + '\'' +
                ", type='" + type + '\'' +
                ", label='" + label + '\'' +
                ", required=" + required +
                '}';
    }
}
