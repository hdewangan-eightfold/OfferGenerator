package com.offergen;

import com.offergen.config.ConfigManager;
import com.offergen.model.FieldConfig;
import com.offergen.service.OfferService;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.test.context.TestPropertySource;

import java.util.List;

import static org.junit.jupiter.api.Assertions.*;

/**
 * Integration tests for the Offer Letter Generator application.
 */
@SpringBootTest
@TestPropertySource(properties = {
        "logging.level.com.offergen=DEBUG"
})
class ApplicationTests {

    @Autowired
    private ConfigManager configManager;

    @Autowired
    private OfferService offerService;

    @Test
    void contextLoads() {
        // Test that Spring context loads successfully
        assertNotNull(configManager);
        assertNotNull(offerService);
    }

    @Test
    void configurationLoads() {
        // Test that configuration is loaded properly
        List<FieldConfig> defaultFields = configManager.getDefaultFields();
        assertNotNull(defaultFields);
        assertFalse(defaultFields.isEmpty());

        // Check that required default fields exist
        assertTrue(defaultFields.stream().anyMatch(field -> "candidateName".equals(field.getName())));
        assertTrue(defaultFields.stream().anyMatch(field -> "position".equals(field.getName())));
        assertTrue(defaultFields.stream().anyMatch(field -> "salary".equals(field.getName())));
        assertTrue(defaultFields.stream().anyMatch(field -> "companyName".equals(field.getName())));
    }

    @Test
    void templatesConfigured() {
        // Test that templates are configured
        String defaultTemplate = configManager.getDefaultTemplate();
        assertNotNull(defaultTemplate);
        assertFalse(defaultTemplate.trim().isEmpty());

        var availableTemplates = configManager.getAvailableTemplates();
        assertNotNull(availableTemplates);
        assertFalse(availableTemplates.isEmpty());
    }

    @Test
    void customFieldOperations() {
        // Test adding and removing custom fields
        FieldConfig customField = new FieldConfig("testField", "text", "Test Field", false);

        // Add custom field
        assertDoesNotThrow(() -> configManager.addCustomField(customField));

        // Verify field exists
        assertTrue(configManager.getFieldByName("testField").isPresent());

        // Remove custom field
        assertTrue(configManager.removeCustomField("testField"));

        // Verify field is removed
        assertFalse(configManager.getFieldByName("testField").isPresent());
    }

    @Test
    void cannotAddDuplicateField() {
        // Test that duplicate fields are rejected
        FieldConfig duplicateField = new FieldConfig("candidateName", "text", "Duplicate", false);

        assertThrows(IllegalArgumentException.class, () -> {
            configManager.addCustomField(duplicateField);
        });
    }

    @Test
    void cannotRemoveDefaultField() {
        // Test that default fields cannot be removed
        assertThrows(IllegalArgumentException.class, () -> {
            configManager.removeCustomField("candidateName");
        });
    }
}
