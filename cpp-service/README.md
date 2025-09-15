# C++ Offer Letter Generation Service

C++ implementation using Crow framework with Inja template engine for offer letter generation.

## Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2019+)
- CMake 3.15 or higher
- Git (for dependency management)

### Platform-Specific Requirements

**macOS:**
```bash
# Install Xcode command line tools
xcode-select --install

# Install CMake via Homebrew (optional)
brew install cmake
```

**Windows:**
- Visual Studio 2019 or later with C++ support
- CMake (via Visual Studio Installer or standalone)

## Quick Setup

### 1. Build Dependencies and Project
```bash
# Clone and build dependencies (first time only)
./setup.sh    # On macOS/Linux
# OR
setup.bat     # On Windows

# Build the project
mkdir build && cd build
cmake ..
make          # On macOS/Linux
# OR
cmake --build . --config Release    # On Windows
```

### 2. Run the Service
```bash
# From build directory
./offer_generator    # On macOS/Linux
# OR
offer_generator.exe  # On Windows
```

### 3. Access the Application
- Web Interface: http://localhost:18080
- API endpoints available at same host

## Project Structure

```
cpp-service/
├── CMakeLists.txt         # CMake build configuration
├── setup.sh / setup.bat   # Dependency setup scripts
├── src/
│   ├── main.cpp           # Main application entry
│   ├── api/               # REST API handlers
│   ├── service/           # Business logic layer
│   ├── config/            # Configuration management
│   └── model/             # Data structures
├── templates/             # Inja HTML templates
├── static/                # CSS, JS, images
├── data/                  # Configuration files
├── build/                 # Build output (generated)
└── external/              # Third-party dependencies (generated)
```

## Dependencies

This project uses the following lightweight C++ libraries:
- **Crow**: Fast and easy web microframework
- **Inja**: Jinja2-like template engine for C++
- **nlohmann/json**: JSON parsing and generation

All dependencies are automatically downloaded and built during setup.

## Configuration

Edit `data/app_config.json` to add custom fields:

```json
{
  "custom_fields": [
    {"name": "bonus_amount", "type": "number", "label": "Signing Bonus"}
  ]
}
```

## API Endpoints

- `GET /` - Web form interface
- `POST /api/generate-offer` - Generate offer letter
- `GET /api/templates` - List available templates
- `POST /api/config/fields` - Add custom field

## Template Variables

Default variables available in templates:
- `candidate_name`, `position`, `salary`, `start_date`, `company_name`
- Custom fields as defined in configuration

## Development Notes

- Port 18080 is used to avoid conflicts with other services
- Static files are embedded in the binary for easy deployment
- Templates support Inja syntax (similar to Jinja2)
- Hot reload is not supported - restart server after template changes
