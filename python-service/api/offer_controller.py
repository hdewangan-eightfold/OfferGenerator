"""REST API controller for offer letter generation."""

from flask import Blueprint, request, jsonify
from service.offer_service import OfferService
from config.config_manager import ConfigManager
from jinja2 import TemplateNotFound


def create_offer_blueprint(config_manager: ConfigManager, offer_service: OfferService) -> Blueprint:
    """Create offer API blueprint.
    
    Args:
        config_manager: Configuration manager instance
        offer_service: Offer service instance
        
    Returns:
        Flask blueprint for offer endpoints
    """
    bp = Blueprint('offer', __name__, url_prefix='/api')
    
    @bp.route('/generate-offer', methods=['POST'])
    def generate_offer():
        """Generate offer letter from form data.
        
        Expected JSON payload:
        {
            "candidate_name": "John Doe",
            "position": "Software Engineer", 
            "salary": 100000,
            "start_date": "2024-01-15",
            "company_name": "TechCorp",
            "template_name": "standard_offer.html" (optional)
        }
        
        Returns:
            JSON response with generated offer HTML and metadata
        """
        try:
            # Get JSON data from request
            if not request.is_json:
                return jsonify({
                    'error': 'Request must contain JSON data',
                    'success': False
                }), 400
            
            form_data = request.get_json()
            if not form_data:
                return jsonify({
                    'error': 'Request body cannot be empty',
                    'success': False
                }), 400
            
            # Extract template name if provided
            template_name = form_data.pop('template_name', None)
            
            # Generate offer
            result = offer_service.generate_offer(form_data, template_name)
            
            return jsonify({
                'success': True,
                'data': result,
                'message': 'Offer letter generated successfully'
            }), 200
            
        except ValueError as e:
            return jsonify({
                'error': str(e),
                'success': False
            }), 400
            
        except TemplateNotFound as e:
            return jsonify({
                'error': str(e),
                'success': False
            }), 404
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/templates', methods=['GET'])
    def get_templates():
        """Get list of available templates.
        
        Returns:
            JSON response with list of available templates
        """
        try:
            templates = offer_service.get_available_templates()
            default_template = config_manager.get_default_template()
            
            return jsonify({
                'success': True,
                'data': {
                    'templates': templates,
                    'default_template': default_template
                },
                'message': 'Templates retrieved successfully'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/templates/<template_name>/preview', methods=['GET'])
    def get_template_preview(template_name):
        """Get template preview with sample data.
        
        Args:
            template_name: Name of template to preview
            
        Returns:
            JSON response with preview HTML and template info
        """
        try:
            preview = offer_service.get_template_preview(template_name)
            
            return jsonify({
                'success': True,
                'data': preview,
                'message': 'Template preview generated successfully'
            }), 200
            
        except TemplateNotFound as e:
            return jsonify({
                'error': str(e),
                'success': False
            }), 404
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/validate-template', methods=['POST'])
    def validate_template():
        """Validate Jinja2 template syntax.
        
        Expected JSON payload:
        {
            "template_content": "<html>...</html>"
        }
        
        Returns:
            JSON response with validation results
        """
        try:
            if not request.is_json:
                return jsonify({
                    'error': 'Request must contain JSON data',
                    'success': False
                }), 400
            
            data = request.get_json()
            template_content = data.get('template_content')
            
            if not template_content:
                return jsonify({
                    'error': 'template_content is required',
                    'success': False
                }), 400
            
            validation_result = offer_service.validate_template_syntax(template_content)
            
            return jsonify({
                'success': True,
                'data': validation_result,
                'message': 'Template validation completed'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    return bp
