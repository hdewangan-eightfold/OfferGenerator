# 🏃‍♂️ How to Run Java Offer Letter Generator

## Option 1: Maven (Recommended)
```bash
# Build and run in one command
mvn spring-boot:run
```

## Option 2: JAR Execution
```bash
# Build JAR file
mvn clean package

# Run the JAR
java -jar target/offer-generator-1.0.0.jar
```

## Option 3: IDE
- Import as Maven project in IntelliJ/Eclipse
- Run `Application.java` main method

## 🌐 Access Points

Once running, access at:
- **Web Interface**: http://localhost:8080
- **API Docs**: http://localhost:8080/api/docs  
- **Health**: http://localhost:8080/health

## ⚡ Quick Test

```bash
# Test health endpoint
curl http://localhost:8080/health

# Expected response:
{
  "status": "healthy",
  "service": "offer-letter-generator",
  "version": "1.0.0", 
  "framework": "Spring Boot",
  "template_engine": "Thymeleaf"
}
```

## 🔧 Configuration

Edit `src/main/resources/application.properties`:
```properties
# Change port
server.port=8081

# Enable debug logging
logging.level.com.offergen=DEBUG
```

Your Java service is ready to run! 🎯
