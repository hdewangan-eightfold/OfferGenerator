# Offer Letter Generation System - Architecture Overview

## System Design

This is a multi-language implementation of an offer letter generation system designed for candidate interviews. Each language implementation provides identical functionality through different technology stacks.

### Core Features
- Web-based form for entering offer details
- Template-based offer letter generation
- REST API for programmatic access
- Configurable custom fields
- Static file template storage
- Highlighted variable display in generated letters

## Language Implementations

### 1. Python Service (Port 5000)
- **Framework**: Flask 3.0
- **Template Engine**: Jinja2
- **Key Libraries**: python-dotenv, jsonschema
- **Setup**: Virtual environment + pip install
- **Templates**: `.html` files with `{{ variable }}` syntax

### 2. Java Service (Port 8080)
- **Framework**: Spring Boot 3.2
- **Template Engine**: Thymeleaf
- **Build Tool**: Maven
- **Setup**: Maven build + JAR execution
- **Templates**: `.html` files with `th:text="${variable}"` syntax

### 3. C++ Service (Port 18080)
- **Framework**: Crow (lightweight HTTP)
- **Template Engine**: Inja (Jinja2-like for C++)
- **Build Tool**: CMake + automatic dependency management
- **Setup**: CMake build with FetchContent
- **Templates**: `.html` files with `{{ variable }}` syntax

## Common Architecture Patterns

### Layer Structure (All Languages)
```
┌─────────────────┐
│   API Layer     │  ← REST endpoints, request handling
├─────────────────┤
│  Service Layer  │  ← Business logic, template processing
├─────────────────┤
│  Config Layer   │  ← Configuration management, custom fields
├─────────────────┤
│   Data Layer    │  ← File-based template and config storage
└─────────────────┘
```

### Configuration System
Each service uses a JSON configuration file with:
- **Default Fields**: Standard offer letter fields (name, position, salary, etc.)
- **Custom Fields**: User-defined fields with type and validation
- **Template Settings**: Available templates and default selection
- **App Settings**: Port, debug mode, application metadata

### Template System
- **Storage**: Static HTML files with embedded template syntax
- **Variables**: Highlighted with yellow background in output
- **Conditional**: Support for optional fields (signing bonus, manager, etc.)
- **Extensibility**: Easy to add new templates by placing files in templates directory

### API Design
All implementations expose consistent REST endpoints:
- `GET /` - Web interface
- `POST /api/generate-offer` - Generate offer letter
- `GET /api/templates` - List available templates
- `POST /api/config/fields` - Add custom field

## Key Design Decisions

### 1. **Multi-Language Approach**
- Same functionality in different languages for interview flexibility
- Language-specific best practices and frameworks
- Isolated services (only one runs at a time)

### 2. **File-Based Storage**
- No database dependencies for simplicity
- Easy template management and version control
- Reduced setup complexity for interview scenarios

### 3. **Configuration-Driven Customization**
- JSON configuration for custom fields
- Runtime extensibility without code changes
- Consistent structure across all languages

### 4. **Lightweight Dependencies**
- Minimal external dependencies
- Standard, well-documented frameworks
- Easy setup on Mac/Windows without complex installations

## Development Workflow

### Adding New Templates
1. Create HTML file in `templates/` directory
2. Use appropriate template syntax for the language
3. Add template reference to `app_config.json`
4. Restart service

### Adding Custom Fields
1. Update `custom_fields` array in `app_config.json`
2. Specify field name, type, label, and required status
3. Use field in templates with conditional logic
4. Service automatically includes in form generation

### Port Configuration
- Python: 5000 (Flask default)
- Java: 8080 (Spring Boot default)
- C++: 18080 (avoiding conflicts)

## Setup Complexity Comparison

| Language | Setup Time | Dependencies | Build Process |
|----------|------------|--------------|---------------|
| Python   | ~2 minutes | pip install  | None (interpreted) |
| Java     | ~3 minutes | Maven        | Maven compile |
| C++      | ~5 minutes | CMake + deps | CMake + make |

## Interview Usage

This structure allows candidates to:
1. Choose their preferred language
2. Quickly understand the architecture
3. Focus on implementation rather than setup
4. Demonstrate language-specific knowledge
5. Show understanding of web service patterns

The consistent API and configuration patterns across languages help evaluate architectural thinking beyond language syntax.
