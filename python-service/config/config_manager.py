"""Configuration manager for the offer letter generation service."""

import json
import os
from typing import Dict, List, Any, Optional


class ConfigManager:
    """Manages application configuration including default and custom fields."""
    
    def __init__(self, config_path: str = None):
        """Initialize configuration manager.
        
        Args:
            config_path: Path to configuration file. If None, uses default path.
        """
        if config_path is None:
            config_path = os.path.join(os.path.dirname(__file__), 'app_config.json')
        self.config_path = config_path
        self._config = self._load_config()
    
    def _load_config(self) -> Dict[str, Any]:
        """Load configuration from JSON file.
        
        Returns:
            Configuration dictionary
            
        Raises:
            FileNotFoundError: If config file doesn't exist
            json.JSONDecodeError: If config file has invalid JSON
        """
        try:
            with open(self.config_path, 'r', encoding='utf-8') as file:
                return json.load(file)
        except FileNotFoundError:
            raise FileNotFoundError(f"Configuration file not found: {self.config_path}")
        except json.JSONDecodeError as e:
            raise json.JSONDecodeError(f"Invalid JSON in config file: {e}")
    
    def get_app_config(self) -> Dict[str, Any]:
        """Get application configuration.
        
        Returns:
            Application configuration dictionary
        """
        return self._config.get('app', {})
    
    def get_default_fields(self) -> List[Dict[str, Any]]:
        """Get default form fields.
        
        Returns:
            List of default field configurations
        """
        return self._config.get('default_fields', [])
    
    def get_custom_fields(self) -> List[Dict[str, Any]]:
        """Get custom form fields.
        
        Returns:
            List of custom field configurations
        """
        return self._config.get('custom_fields', [])
    
    def get_all_fields(self) -> List[Dict[str, Any]]:
        """Get all form fields (default + custom).
        
        Returns:
            List of all field configurations
        """
        return self.get_default_fields() + self.get_custom_fields()
    
    def get_template_config(self) -> Dict[str, Any]:
        """Get template configuration.
        
        Returns:
            Template configuration dictionary
        """
        return self._config.get('templates', {})
    
    def get_available_templates(self) -> List[Dict[str, str]]:
        """Get list of available templates.
        
        Returns:
            List of template configurations with name and description
        """
        template_config = self.get_template_config()
        return template_config.get('available_templates', [])
    
    def get_default_template(self) -> str:
        """Get default template name.
        
        Returns:
            Default template filename
        """
        template_config = self.get_template_config()
        return template_config.get('default_template', 'standard_offer.html')
    
    def add_custom_field(self, field_config: Dict[str, Any]) -> None:
        """Add a new custom field to configuration.
        
        Args:
            field_config: Field configuration dictionary with name, type, label, required
        """
        # Validate field configuration
        required_keys = ['name', 'type', 'label', 'required']
        for key in required_keys:
            if key not in field_config:
                raise ValueError(f"Missing required key in field config: {key}")
        
        # Add to custom fields
        self._config.setdefault('custom_fields', []).append(field_config)
        
        # Save to file
        self._save_config()
    
    def remove_custom_field(self, field_name: str) -> bool:
        """Remove a custom field from configuration.
        
        Args:
            field_name: Name of the field to remove
            
        Returns:
            True if field was removed, False if not found
        """
        custom_fields = self._config.get('custom_fields', [])
        original_count = len(custom_fields)
        
        # Remove field with matching name
        self._config['custom_fields'] = [
            field for field in custom_fields 
            if field.get('name') != field_name
        ]
        
        field_removed = len(self._config['custom_fields']) < original_count
        if field_removed:
            self._save_config()
        
        return field_removed
    
    def _save_config(self) -> None:
        """Save current configuration to file."""
        with open(self.config_path, 'w', encoding='utf-8') as file:
            json.dump(self._config, file, indent=2, ensure_ascii=False)
    
    def get_field_by_name(self, field_name: str) -> Optional[Dict[str, Any]]:
        """Get field configuration by name.
        
        Args:
            field_name: Name of the field to find
            
        Returns:
            Field configuration dictionary or None if not found
        """
        for field in self.get_all_fields():
            if field.get('name') == field_name:
                return field
        return None
    
    def validate_form_data(self, form_data: Dict[str, Any]) -> List[str]:
        """Validate form data against field configurations.
        
        Args:
            form_data: Form data to validate
            
        Returns:
            List of validation error messages (empty if valid)
        """
        errors = []
        all_fields = self.get_all_fields()
        
        for field in all_fields:
            field_name = field.get('name')
            field_label = field.get('label', field_name)
            is_required = field.get('required', False)
            field_type = field.get('type', 'text')
            
            value = form_data.get(field_name)
            
            # Check required fields
            if is_required and (value is None or str(value).strip() == ''):
                errors.append(f"{field_label} is required")
                continue
            
            # Skip validation for empty optional fields
            if not value or str(value).strip() == '':
                continue
            
            # Type-specific validation
            if field_type == 'number':
                try:
                    float(value)
                except (ValueError, TypeError):
                    errors.append(f"{field_label} must be a valid number")
            elif field_type == 'date':
                # Basic date format check (could be enhanced)
                if len(str(value).strip()) < 8:  # Minimum date length
                    errors.append(f"{field_label} must be a valid date")
        
        return errors
