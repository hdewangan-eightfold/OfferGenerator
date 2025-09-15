package com.offergen;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.boot.context.properties.EnableConfigurationProperties;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.HashMap;
import java.util.Map;

/**
 * Main Spring Boot application for the Offer Letter Generator service.
 * 
 * This application provides both a web interface and REST API for generating
 * offer letters from customizable templates using Thymeleaf.
 */
@SpringBootApplication
@EnableConfigurationProperties
public class Application {

    public static void main(String[] args) {
        // Print startup banner
        System.out.println("=" + "=".repeat(60));
        System.out.println("🎯 Offer Letter Generator - Java Service");
        System.out.println("=" + "=".repeat(60));

        SpringApplication app = new SpringApplication(Application.class);
        app.run(args);

        System.out.println("🌐 Web Interface: http://localhost:8080");
        System.out.println("🔧 API Documentation: http://localhost:8080/api/docs");
        System.out.println("❤️  Health Check: http://localhost:8080/health");
        System.out.println("=" + "=".repeat(60));
        System.out.println("Press Ctrl+C to stop the server");
        System.out.println();
    }

    /**
     * Health check endpoint for monitoring application status.
     */
    @RestController
    public static class HealthController {

        @GetMapping("/health")
        public Map<String, Object> health() {
            Map<String, Object> health = new HashMap<>();
            health.put("status", "healthy");
            health.put("service", "offer-letter-generator");
            health.put("version", "1.0.0");
            health.put("framework", "Spring Boot");
            health.put("template_engine", "Thymeleaf");
            return health;
        }
    }
}
