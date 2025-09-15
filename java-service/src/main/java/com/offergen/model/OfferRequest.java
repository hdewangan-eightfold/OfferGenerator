package com.offergen.model;

import com.fasterxml.jackson.annotation.JsonAnyGetter;
import com.fasterxml.jackson.annotation.JsonAnySetter;
import jakarta.validation.constraints.NotBlank;

import java.util.HashMap;
import java.util.Map;

/**
 * DTO for offer generation requests.
 * Supports dynamic fields through additionalProperties map.
 */
public class OfferRequest {

    @NotBlank(message = "Candidate name is required")
    private String candidateName;

    @NotBlank(message = "Position is required")
    private String position;

    @NotBlank(message = "Company name is required")
    private String companyName;

    private String templateName;

    // Store additional dynamic fields
    private Map<String, Object> additionalProperties = new HashMap<>();

    // Default constructor
    public OfferRequest() {
    }

    // Getters and setters for core fields
    public String getCandidateName() {
        return candidateName;
    }

    public void setCandidateName(String candidateName) {
        this.candidateName = candidateName;
    }

    public String getPosition() {
        return position;
    }

    public void setPosition(String position) {
        this.position = position;
    }

    public String getCompanyName() {
        return companyName;
    }

    public void setCompanyName(String companyName) {
        this.companyName = companyName;
    }

    public String getTemplateName() {
        return templateName;
    }

    public void setTemplateName(String templateName) {
        this.templateName = templateName;
    }

    // Handle dynamic properties
    @JsonAnyGetter
    public Map<String, Object> getAdditionalProperties() {
        return additionalProperties;
    }

    @JsonAnySetter
    public void setAdditionalProperty(String name, Object value) {
        this.additionalProperties.put(name, value);
    }

    /**
     * Get all form data as a single map including core and additional fields.
     */
    public Map<String, Object> getAllFields() {
        Map<String, Object> allFields = new HashMap<>(additionalProperties);
        allFields.put("candidateName", candidateName);
        allFields.put("position", position);
        allFields.put("companyName", companyName);
        return allFields;
    }

    @Override
    public String toString() {
        return "OfferRequest{" +
                "candidateName='" + candidateName + '\'' +
                ", position='" + position + '\'' +
                ", companyName='" + companyName + '\'' +
                ", templateName='" + templateName + '\'' +
                ", additionalProperties=" + additionalProperties +
                '}';
    }
}
