# 🚀 Getting Started with Java Offer Letter Generator

Spring Boot implementation with Thymeleaf template engine for offer letter generation.

## Prerequisites

- **Java 17 or higher** (required)
- **Maven 3.6 or higher** (required)

### Quick Install Check
```bash
# Check Java version
java -version

# Check Maven version  
mvn -version
```

### Install Dependencies (if needed)

**macOS:**
```bash
# Install Java 17 via Homebrew
brew install openjdk@17

# Install Maven
brew install maven
```

**Windows:**
- Download Java 17 from [Oracle](https://www.oracle.com/java/technologies/downloads/) or [OpenJDK](https://openjdk.org/)
- Download Maven from [Apache Maven](https://maven.apache.org/download.cgi)

## Quick Start (3 minutes)

### 1. Build the Project
```bash
# Navigate to java-service directory
cd java-service

# Build and install dependencies
mvn clean install
```

### 2. Run the Service
```bash
# Run using Maven (recommended for development)
mvn spring-boot:run

# OR run the JAR directly
java -jar target/offer-generator-1.0.0.jar
```

### 3. Access the Application
- **Web Interface**: http://localhost:8080
- **API Documentation**: http://localhost:8080/api/docs  
- **Health Check**: http://localhost:8080/health

## 🎯 What You'll See

1. **Spring Boot Startup**: Clean console output with service information
2. **Modern Web Form**: Thymeleaf-powered responsive interface
3. **Three Template Options**: Standard, Executive, Internship offers
4. **REST API**: Full JSON API with comprehensive endpoints
5. **Variable Highlighting**: Generated offers with highlighted substitutions

## 📋 Example Usage

### Web Interface
1. Fill out the form:
   - **Candidate Name**: "Sarah Johnson"  
   - **Position**: "Senior Java Developer"
   - **Salary**: 110000
   - **Start Date**: 2024-02-01
   - **Company**: "TechCorp Inc"

2. Select template (Standard/Executive/Internship)
3. Click "Generate Offer Letter" 
4. Get beautiful HTML with highlighted variables

### REST API
```bash
# Generate offer letter
curl -X POST http://localhost:8080/api/generate-offer \
  -H "Content-Type: application/json" \
  -d '{
    "candidateName": "Sarah Johnson",
    "position": "Senior Java Developer", 
    "salary": 110000,
    "startDate": "2024-02-01",
    "companyName": "TechCorp Inc"
  }'

# Get available templates
curl http://localhost:8080/api/templates

# Add custom field
curl -X POST http://localhost:8080/api/config/fields \
  -H "Content-Type: application/json" \
  -d '{
    "name": "department",
    "type": "text",
    "label": "Department", 
    "required": false
  }'
```

## 🔧 Configuration

Edit `src/main/resources/data/app-config.json`:

```json
{
  "customFields": [
    {
      "name": "bonus_amount", 
      "type": "number",
      "label": "Signing Bonus",
      "required": false
    }
  ]
}
```

## 📁 Project Structure

```
java-service/
├── pom.xml                           # Maven configuration
├── src/main/java/com/offergen/
│   ├── Application.java              # Main Spring Boot app
│   ├── api/                          # REST API controllers  
│   │   ├── OfferController.java      # Offer generation endpoints
│   │   └── ConfigController.java     # Configuration endpoints
│   ├── controller/
│   │   └── WebController.java        # Web form controller
│   ├── service/
│   │   └── OfferService.java         # Business logic
│   ├── config/
│   │   ├── ConfigManager.java        # Configuration management
│   │   └── AppConfig.java            # Config model
│   └── model/                        # Data models & DTOs
│       ├── FieldConfig.java
│       ├── OfferRequest.java
│       ├── OfferResponse.java
│       └── TemplateConfig.java
├── src/main/resources/
│   ├── application.properties        # Spring configuration
│   ├── data/
│   │   └── app-config.json          # Application settings
│   └── templates/                    # Thymeleaf templates
│       ├── form.html                # Web interface
│       ├── standard-offer.html      # Standard template
│       ├── executive-offer.html     # Executive template  
│       ├── internship-offer.html    # Internship template
│       └── error.html               # Error page
└── target/                          # Build output (generated)
```

## 🎨 Templates

### Standard Offer (`standard-offer.html`)
- Clean, professional Thymeleaf template
- Standard business format
- Suitable for most positions

### Executive Offer (`executive-offer.html`)  
- Formal letterhead design
- Compensation table layout
- Board-level language and confidentiality

### Internship Offer (`internship-offer.html`)
- Friendly, welcoming design
- Program-focused content
- Student-oriented language

## 🔍 API Endpoints

| Endpoint | Method | Description |
|----------|---------|-------------|
| `/` | GET | Web form interface |
| `/health` | GET | Health check |
| `/api/docs` | GET | API documentation |
| `/api/generate-offer` | POST | Generate offer letter |
| `/api/templates` | GET | List available templates |
| `/api/templates/{name}/preview` | GET | Preview template |
| `/api/config/fields` | GET | Get form fields |
| `/api/config/fields` | POST | Add custom field |
| `/api/config/fields/{name}` | DELETE | Remove custom field |
| `/api/config/validate` | POST | Validate form data |

## 🏗️ Building for Production

```bash
# Create production JAR
mvn clean package -Pprod

# Run production build  
java -jar target/offer-generator-1.0.0.jar --spring.profiles.active=prod
```

## 🚨 Troubleshooting

**Maven not found**: Install Maven via package manager or download from Apache  
**Java version**: Ensure Java 17+ with `java -version`  
**Port 8080 in use**: Stop other services or change `server.port` in `application.properties`  
**Template not found**: Check template name matches `app-config.json`  
**Build fails**: Run `mvn clean install -X` for detailed error output

## 🎉 Success Indicators

✅ Maven build completes without errors  
✅ Spring Boot starts and shows startup banner  
✅ Web interface loads at http://localhost:8080  
✅ Form generates offers with highlighted variables  
✅ API endpoints return proper JSON responses  
✅ All three templates work correctly  
✅ Custom fields can be added via API

Your Java offer letter generator is ready for enterprise use! 🚀
