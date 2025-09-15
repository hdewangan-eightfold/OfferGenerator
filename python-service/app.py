#!/usr/bin/env python3
"""
Flask application for offer letter generation service.

This is the main entry point for the Python-based offer letter generation system.
It provides both a web interface and REST API for generating offer letters from templates.
"""

import os
import sys
from flask import Flask, render_template, request, redirect, url_for, flash
from config.config_manager import ConfigManager
from service.offer_service import OfferService
from api.offer_controller import create_offer_blueprint
from api.config_controller import create_config_blueprint


def create_app(config_path: str = None) -> Flask:
    """Create and configure Flask application.
    
    Args:
        config_path: Optional path to configuration file
        
    Returns:
        Configured Flask application
    """
    app = Flask(__name__)
    
    # Configure Flask
    app.config['SECRET_KEY'] = os.environ.get('SECRET_KEY', 'dev-secret-key-change-in-production')
    app.config['DEBUG'] = os.environ.get('FLASK_DEBUG', 'True').lower() == 'true'
    
    # Initialize services
    try:
        config_manager = ConfigManager(config_path)
        offer_service = OfferService(config_manager)
    except Exception as e:
        print(f"Error initializing services: {e}")
        sys.exit(1)
    
    # Register API blueprints
    app.register_blueprint(create_offer_blueprint(config_manager, offer_service))
    app.register_blueprint(create_config_blueprint(config_manager))
    
    @app.route('/', methods=['GET', 'POST'])
    def index():
        """Main page with offer generation form."""
        try:
            # Get configuration data
            app_config = config_manager.get_app_config()
            all_fields = config_manager.get_all_fields()
            available_templates = config_manager.get_available_templates()
            default_template = config_manager.get_default_template()
            
            if request.method == 'GET':
                return render_template(
                    'form.html',
                    app_config=app_config,
                    all_fields=all_fields,
                    available_templates=available_templates,
                    default_template=default_template,
                    form_data={}
                )
            
            # Handle POST request
            form_data = request.form.to_dict()
            action = form_data.pop('action', 'generate')
            template_name = form_data.pop('template_name', None)
            
            if action == 'preview':
                # Generate template preview
                try:
                    preview = offer_service.get_template_preview(template_name or default_template)
                    return render_template(
                        'form.html',
                        app_config=app_config,
                        all_fields=all_fields,
                        available_templates=available_templates,
                        default_template=default_template,
                        form_data=form_data,
                        generated_offer=preview,
                        success="Template preview generated successfully!"
                    )
                except Exception as e:
                    return render_template(
                        'form.html',
                        app_config=app_config,
                        all_fields=all_fields,
                        available_templates=available_templates,
                        default_template=default_template,
                        form_data=form_data,
                        error=f"Preview generation failed: {str(e)}"
                    )
            
            elif action == 'generate':
                # Generate actual offer letter
                try:
                    # Validate form data
                    validation_errors = config_manager.validate_form_data(form_data)
                    if validation_errors:
                        return render_template(
                            'form.html',
                            app_config=app_config,
                            all_fields=all_fields,
                            available_templates=available_templates,
                            default_template=default_template,
                            form_data=form_data,
                            error=f"Please fix the following errors: {', '.join(validation_errors)}"
                        )
                    
                    # Generate offer
                    result = offer_service.generate_offer(form_data, template_name)
                    
                    return render_template(
                        'form.html',
                        app_config=app_config,
                        all_fields=all_fields,
                        available_templates=available_templates,
                        default_template=default_template,
                        form_data={},  # Clear form after successful generation
                        generated_offer=result,
                        success="Offer letter generated successfully!"
                    )
                    
                except Exception as e:
                    return render_template(
                        'form.html',
                        app_config=app_config,
                        all_fields=all_fields,
                        available_templates=available_templates,
                        default_template=default_template,
                        form_data=form_data,
                        error=f"Offer generation failed: {str(e)}"
                    )
            
            else:
                return render_template(
                    'form.html',
                    app_config=app_config,
                    all_fields=all_fields,
                    available_templates=available_templates,
                    default_template=default_template,
                    form_data=form_data,
                    error="Invalid action specified"
                )
                
        except Exception as e:
            return f"Application error: {str(e)}", 500
    
    @app.route('/health')
    def health_check():
        """Health check endpoint."""
        try:
            # Basic health checks
            config_manager.get_app_config()
            templates = config_manager.get_available_templates()
            
            return {
                'status': 'healthy',
                'service': 'offer-letter-generator',
                'version': '1.0.0',
                'templates_available': len(templates),
                'endpoints': [
                    '/api/generate-offer',
                    '/api/templates',
                    '/api/config/fields'
                ]
            }
        except Exception as e:
            return {'status': 'unhealthy', 'error': str(e)}, 500
    
    @app.route('/api/docs')
    def api_docs():
        """Simple API documentation."""
        return {
            'title': 'Offer Letter Generator API',
            'version': '1.0.0',
            'description': 'REST API for generating offer letters from templates',
            'endpoints': {
                'POST /api/generate-offer': {
                    'description': 'Generate offer letter from form data',
                    'body': {
                        'candidate_name': 'string (required)',
                        'position': 'string (required)',
                        'salary': 'number (required)',
                        'start_date': 'string (required)',
                        'company_name': 'string (required)',
                        'template_name': 'string (optional)'
                    }
                },
                'GET /api/templates': {
                    'description': 'Get list of available templates'
                },
                'GET /api/templates/<name>/preview': {
                    'description': 'Get template preview with sample data'
                },
                'GET /api/config/fields': {
                    'description': 'Get all form field configurations'
                },
                'POST /api/config/fields': {
                    'description': 'Add custom form field',
                    'body': {
                        'name': 'string (required)',
                        'type': 'string (required): text|number|date',
                        'label': 'string (required)',
                        'required': 'boolean (required)'
                    }
                },
                'POST /api/config/validate': {
                    'description': 'Validate form data against field configurations'
                }
            }
        }
    
    @app.errorhandler(404)
    def not_found(error):
        """Handle 404 errors."""
        return {'error': 'Not found', 'message': 'The requested resource was not found'}, 404
    
    @app.errorhandler(500)
    def internal_error(error):
        """Handle 500 errors."""
        return {'error': 'Internal server error', 'message': 'An internal error occurred'}, 500
    
    return app


def main():
    """Main entry point for running the application."""
    # Check Python version
    if sys.version_info < (3, 8):
        print("Error: Python 3.8 or higher is required")
        sys.exit(1)
    
    # Get configuration
    config_path = os.environ.get('CONFIG_PATH')
    port = int(os.environ.get('PORT', 5000))
    host = os.environ.get('HOST', '127.0.0.1')
    debug = os.environ.get('FLASK_DEBUG', 'True').lower() == 'true'
    
    # Create application
    try:
        app = create_app(config_path)
    except Exception as e:
        print(f"Failed to create application: {e}")
        sys.exit(1)
    
    # Print startup information
    print("=" * 60)
    print("🎯 Offer Letter Generator - Python Service")
    print("=" * 60)
    print(f"🌐 Web Interface: http://{host}:{port}")
    print(f"🔧 API Documentation: http://{host}:{port}/api/docs")
    print(f"❤️  Health Check: http://{host}:{port}/health")
    print("=" * 60)
    print("Press Ctrl+C to stop the server")
    print()
    
    # Run application
    try:
        app.run(host=host, port=port, debug=debug)
    except KeyboardInterrupt:
        print("\n👋 Server stopped by user")
    except Exception as e:
        print(f"❌ Server error: {e}")
        sys.exit(1)


if __name__ == '__main__':
    main()
