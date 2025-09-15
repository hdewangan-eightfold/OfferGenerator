package com.offergen.model;

import java.time.LocalDateTime;
import java.util.Map;

/**
 * DTO for offer generation responses.
 */
public class OfferResponse {

    private String html;
    private String templateName;
    private Map<String, Object> variables;
    private OfferMetadata metadata;

    // Default constructor
    public OfferResponse() {
    }

    public OfferResponse(String html, String templateName, Map<String, Object> variables, OfferMetadata metadata) {
        this.html = html;
        this.templateName = templateName;
        this.variables = variables;
        this.metadata = metadata;
    }

    // Getters and setters
    public String getHtml() {
        return html;
    }

    public void setHtml(String html) {
        this.html = html;
    }

    public String getTemplateName() {
        return templateName;
    }

    public void setTemplateName(String templateName) {
        this.templateName = templateName;
    }

    public Map<String, Object> getVariables() {
        return variables;
    }

    public void setVariables(Map<String, Object> variables) {
        this.variables = variables;
    }

    public OfferMetadata getMetadata() {
        return metadata;
    }

    public void setMetadata(OfferMetadata metadata) {
        this.metadata = metadata;
    }

    /**
     * Metadata about the generated offer.
     */
    public static class OfferMetadata {
        private String candidateName;
        private String position;
        private String companyName;
        private LocalDateTime generatedAt;

        public OfferMetadata() {
        }

        public OfferMetadata(String candidateName, String position, String companyName) {
            this.candidateName = candidateName;
            this.position = position;
            this.companyName = companyName;
            this.generatedAt = LocalDateTime.now();
        }

        // Getters and setters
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

        public LocalDateTime getGeneratedAt() {
            return generatedAt;
        }

        public void setGeneratedAt(LocalDateTime generatedAt) {
            this.generatedAt = generatedAt;
        }
    }
}
