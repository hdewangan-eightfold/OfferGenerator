# 🎬 Python Offer Letter Generator - Demo Guide

## Quick Demo (30 seconds)

### 1. Start the Server
```bash
cd python-service
source venv/bin/activate
python app.py
```

You'll see:
```
============================================================
🎯 Offer Letter Generator - Python Service
============================================================
🌐 Web Interface: http://127.0.0.1:5000
🔧 API Documentation: http://127.0.0.1:5000/api/docs
❤️  Health Check: http://127.0.0.1:5000/health
============================================================
Press Ctrl+C to stop the server
```

### 2. Open Browser
Go to: **http://localhost:5000**

### 3. Fill Demo Form
```
Template: Standard Offer Letter
Candidate Name: Alex Johnson
Position: Senior Software Engineer  
Annual Salary: 120000
Start Date: 2024-02-15
Company Name: TechCorp Inc
Signing Bonus: 15000 (optional)
Reporting Manager: Sarah Wilson (optional)
```

### 4. Generate Offer
Click **"🎯 Generate Offer Letter"**

### 5. See Results
- Beautiful HTML offer letter
- All variables highlighted in yellow
- Print and copy functionality
- Professional formatting

## 🔥 Advanced Demo Features

### Template Preview
- Click **"👁️ Preview Template"** to see template with sample data
- Switch between Standard/Executive/Internship templates
- No form data required for preview

### API Testing
```bash
# Test API endpoint
curl -X POST http://localhost:5000/api/generate-offer \
  -H "Content-Type: application/json" \
  -d '{
    "candidate_name": "Alex Johnson",
    "position": "Senior Software Engineer",
    "salary": 120000,
    "start_date": "2024-02-15", 
    "company_name": "TechCorp Inc",
    "signing_bonus": 15000
  }'
```

### Custom Fields Demo
```bash
# Add custom field via API
curl -X POST http://localhost:5000/api/config/fields \
  -H "Content-Type: application/json" \
  -d '{
    "name": "department",
    "type": "text", 
    "label": "Department",
    "required": false
  }'

# Refresh browser - new field appears in form!
```

### Template Switching
- Try Executive template for formal offers
- Try Internship template for student positions
- Each has unique styling and content structure

## 🎯 Expected Output

### Standard Offer Letter
- Clean, professional layout
- Highlighted candidate details
- Standard terms and conditions
- Signature section

### Executive Offer
- Formal letterhead design
- Compensation table format
- Executive-level language
- Confidentiality notices

### Internship Offer  
- Friendly, welcoming tone
- Program details and objectives
- Learning-focused content
- Colorful, engaging design

## 📱 Form Features

### Smart Form
- Auto-saves data in browser localStorage
- Validates required fields
- Type checking (numbers, dates)
- Responsive mobile design

### Interactive Elements  
- Loading animations
- Success/error messages
- Print functionality
- Copy to clipboard
- Form reset option

### Developer Experience
- Live form validation
- Clear error messages
- API endpoint testing
- Health check monitoring

## 🚨 Common Demo Issues

**Port 5000 in use?**
- Stop other services: `lsof -ti:5000 | xargs kill`
- Or change port in app.py

**Template not found?**
- Check templates/ directory has all 3 HTML files
- Verify config/app_config.json template references

**Import errors?**  
- Ensure virtual environment: `source venv/bin/activate`
- Check all dependencies: `pip list`

## 🎉 Success Indicators

✅ Server starts without errors
✅ Web form loads with all fields  
✅ Template preview works
✅ Offer generation produces highlighted HTML
✅ API endpoints return JSON responses
✅ Custom fields can be added
✅ All 3 templates work correctly

Your Python offer letter generator is production-ready! 🚀
