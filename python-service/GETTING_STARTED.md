# 🚀 Getting Started with Python Offer Letter Generator

## Quick Start (2 minutes)

### 1. Install Dependencies
```bash
# Create and activate virtual environment
python3 -m venv venv
source venv/bin/activate  # On Windows: venv\Scripts\activate

# Install packages
pip install -r requirements.txt
```

### 2. Run the Service
```bash
python app.py
```

### 3. Open Your Browser
Go to: http://localhost:5000

## 🎯 What You'll See

1. **Beautiful Web Form**: Modern, responsive interface for entering offer details
2. **Multiple Templates**: Choose from Standard, Executive, or Internship templates
3. **Dynamic Fields**: Form fields automatically generated from configuration
4. **Live Preview**: Preview templates with sample data before generating
5. **Highlighted Variables**: Generated offers highlight all variable substitutions

## 📋 Example Usage

### Web Interface
1. Fill out the form with candidate details:
   - Name: "Sarah Johnson"
   - Position: "Senior Developer"
   - Salary: 95000
   - Start Date: 2024-02-01
   - Company: "TechCorp Inc"

2. Select template (Standard, Executive, or Internship)
3. Click "Generate Offer Letter"
4. Get beautiful HTML output with highlighted variables

### REST API
```bash
# Generate offer letter
curl -X POST http://localhost:5000/api/generate-offer \
  -H "Content-Type: application/json" \
  -d '{
    "candidate_name": "Sarah Johnson",
    "position": "Senior Developer",
    "salary": 95000,
    "start_date": "2024-02-01",
    "company_name": "TechCorp Inc"
  }'

# Get available templates
curl http://localhost:5000/api/templates

# Add custom field
curl -X POST http://localhost:5000/api/config/fields \
  -H "Content-Type: application/json" \
  -d '{
    "name": "department",
    "type": "text",
    "label": "Department",
    "required": false
  }'
```

## 🔧 Configuration

Edit `config/app_config.json` to:
- Add/remove custom fields
- Modify default values
- Add new templates
- Change validation rules

## 📁 Project Structure

```
python-service/
├── app.py                  # Main Flask application
├── requirements.txt        # Python dependencies
├── config/
│   ├── __init__.py
│   ├── config_manager.py   # Configuration management
│   └── app_config.json     # App settings & field definitions
├── service/
│   ├── __init__.py
│   └── offer_service.py    # Business logic for offer generation
├── api/
│   ├── __init__.py
│   ├── offer_controller.py # REST API for offers
│   └── config_controller.py # REST API for configuration
├── templates/
│   ├── form.html           # Web interface
│   ├── standard_offer.html # Standard offer template
│   ├── executive_offer.html # Executive offer template
│   └── internship_offer.html # Internship offer template
```

## 🎨 Templates

### Standard Offer
- Clean, professional design
- All standard fields
- Suitable for most positions

### Executive Offer
- Formal, sophisticated layout
- Compensation table
- Confidentiality notices
- Board-level language

### Internship Offer
- Friendly, welcoming tone
- Learning objectives
- Program details
- Student-focused content

## 🔍 API Endpoints

- `GET /` - Web interface
- `GET /health` - Health check
- `GET /api/docs` - API documentation
- `POST /api/generate-offer` - Generate offer letter
- `GET /api/templates` - List templates
- `GET /api/templates/<name>/preview` - Preview template
- `GET /api/config/fields` - Get form fields
- `POST /api/config/fields` - Add custom field
- `DELETE /api/config/fields/<name>` - Remove custom field
- `POST /api/config/validate` - Validate form data

## 🚨 Troubleshooting

**Import errors**: Make sure virtual environment is activated
**Template not found**: Check template name matches config file
**Port already in use**: Stop other services or change port in app.py
**Form validation errors**: Check required fields in config

## 🎉 Success! 

Your Python offer letter generator is now running! The service provides both a web interface and REST API for generating professional offer letters with customizable templates and dynamic field configuration.
