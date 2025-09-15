"""REST API controller for configuration management."""

from flask import Blueprint, request, jsonify
from config.config_manager import ConfigManager


def create_config_blueprint(config_manager: ConfigManager) -> Blueprint:
    """Create configuration API blueprint.
    
    Args:
        config_manager: Configuration manager instance
        
    Returns:
        Flask blueprint for configuration endpoints
    """
    bp = Blueprint('config', __name__, url_prefix='/api/config')
    
    @bp.route('/fields', methods=['GET'])
    def get_fields():
        """Get all form fields (default + custom).
        
        Returns:
            JSON response with all field configurations
        """
        try:
            default_fields = config_manager.get_default_fields()
            custom_fields = config_manager.get_custom_fields()
            all_fields = config_manager.get_all_fields()
            
            return jsonify({
                'success': True,
                'data': {
                    'default_fields': default_fields,
                    'custom_fields': custom_fields,
                    'all_fields': all_fields
                },
                'message': 'Fields retrieved successfully'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/fields', methods=['POST'])
    def add_custom_field():
        """Add a new custom field.
        
        Expected JSON payload:
        {
            "name": "field_name",
            "type": "text|number|date",
            "label": "Field Label",
            "required": true|false
        }
        
        Returns:
            JSON response confirming field addition
        """
        try:
            if not request.is_json:
                return jsonify({
                    'error': 'Request must contain JSON data',
                    'success': False
                }), 400
            
            field_config = request.get_json()
            if not field_config:
                return jsonify({
                    'error': 'Request body cannot be empty',
                    'success': False
                }), 400
            
            # Validate required fields
            required_fields = ['name', 'type', 'label', 'required']
            missing_fields = [field for field in required_fields if field not in field_config]
            if missing_fields:
                return jsonify({
                    'error': f'Missing required fields: {", ".join(missing_fields)}',
                    'success': False
                }), 400
            
            # Validate field type
            valid_types = ['text', 'number', 'date']
            if field_config['type'] not in valid_types:
                return jsonify({
                    'error': f'Invalid field type. Must be one of: {", ".join(valid_types)}',
                    'success': False
                }), 400
            
            # Check if field already exists
            existing_field = config_manager.get_field_by_name(field_config['name'])
            if existing_field:
                return jsonify({
                    'error': f'Field with name "{field_config["name"]}" already exists',
                    'success': False
                }), 409
            
            # Add custom field
            config_manager.add_custom_field(field_config)
            
            return jsonify({
                'success': True,
                'data': field_config,
                'message': 'Custom field added successfully'
            }), 201
            
        except ValueError as e:
            return jsonify({
                'error': str(e),
                'success': False
            }), 400
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/fields/<field_name>', methods=['DELETE'])
    def remove_custom_field(field_name):
        """Remove a custom field.
        
        Args:
            field_name: Name of field to remove
            
        Returns:
            JSON response confirming field removal
        """
        try:
            # Check if field exists and is custom (not default)
            field = config_manager.get_field_by_name(field_name)
            if not field:
                return jsonify({
                    'error': f'Field "{field_name}" not found',
                    'success': False
                }), 404
            
            # Check if it's a default field (cannot be removed)
            default_field_names = [f['name'] for f in config_manager.get_default_fields()]
            if field_name in default_field_names:
                return jsonify({
                    'error': f'Cannot remove default field "{field_name}"',
                    'success': False
                }), 403
            
            # Remove field
            removed = config_manager.remove_custom_field(field_name)
            if not removed:
                return jsonify({
                    'error': f'Failed to remove field "{field_name}"',
                    'success': False
                }), 500
            
            return jsonify({
                'success': True,
                'message': f'Custom field "{field_name}" removed successfully'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/app', methods=['GET'])
    def get_app_config():
        """Get application configuration.
        
        Returns:
            JSON response with application configuration
        """
        try:
            app_config = config_manager.get_app_config()
            template_config = config_manager.get_template_config()
            
            return jsonify({
                'success': True,
                'data': {
                    'app': app_config,
                    'templates': template_config
                },
                'message': 'Application configuration retrieved successfully'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    @bp.route('/validate', methods=['POST'])
    def validate_form_data():
        """Validate form data against field configurations.
        
        Expected JSON payload:
        {
            "candidate_name": "John Doe",
            "position": "Software Engineer",
            ...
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
            
            form_data = request.get_json()
            if form_data is None:
                return jsonify({
                    'error': 'Request body cannot be empty',
                    'success': False
                }), 400
            
            validation_errors = config_manager.validate_form_data(form_data)
            
            is_valid = len(validation_errors) == 0
            
            return jsonify({
                'success': True,
                'data': {
                    'valid': is_valid,
                    'errors': validation_errors
                },
                'message': 'Form validation completed'
            }), 200
            
        except Exception as e:
            return jsonify({
                'error': f'Internal server error: {str(e)}',
                'success': False
            }), 500
    
    return bp
