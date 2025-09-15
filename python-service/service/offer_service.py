"""Offer generation service for processing templates and generating offer letters."""

import os
import json
from typing import Dict, Any, Optional
from jinja2 import Environment, FileSystemLoader, Template, TemplateNotFound
from config.config_manager import ConfigManager


class OfferService:
    """Service for generating offer letters from templates."""
    
    def __init__(self, config_manager: ConfigManager, templates_dir: str = None):
        """Initialize offer service.
        
        Args:
            config_manager: Configuration manager instance
            templates_dir: Directory containing templates. If None, uses default.
        """
        self.config_manager = config_manager
        
        if templates_dir is None:
            templates_dir = os.path.join(
                os.path.dirname(os.path.dirname(__file__)), 'templates'
            )
        
        self.templates_dir = templates_dir
        self.jinja_env = Environment(
            loader=FileSystemLoader(templates_dir),
            autoescape=True
        )
    
    def generate_offer(
        self, 
        form_data: Dict[str, Any], 
        template_name: str = None
    ) -> Dict[str, Any]:
        """Generate offer letter from form data and template.
        
        Args:
            form_data: Form data containing offer details
            template_name: Name of template to use. If None, uses default template.
            
        Returns:
            Dictionary containing generated HTML and metadata
            
        Raises:
            ValueError: If form data is invalid
            TemplateNotFound: If specified template doesn't exist
        """
        # Validate form data
        validation_errors = self.config_manager.validate_form_data(form_data)
        if validation_errors:
            raise ValueError(f"Form validation failed: {', '.join(validation_errors)}")
        
        # Use default template if none specified
        if template_name is None:
            template_name = self.config_manager.get_default_template()
        
        # Verify template exists
        if not self._template_exists(template_name):
            available = [t['name'] for t in self.config_manager.get_available_templates()]
            raise TemplateNotFound(
                f"Template '{template_name}' not found. Available templates: {available}"
            )
        
        # Process template variables
        template_variables = self._prepare_template_variables(form_data)
        
        # Render template
        try:
            template = self.jinja_env.get_template(template_name)
            rendered_html = template.render(**template_variables)
        except Exception as e:
            raise RuntimeError(f"Template rendering failed: {str(e)}")
        
        return {
            'html': rendered_html,
            'template_name': template_name,
            'variables': template_variables,
            'metadata': {
                'candidate_name': template_variables.get('candidate_name', 'Unknown'),
                'position': template_variables.get('position', 'Unknown'),
                'company_name': template_variables.get('company_name', 'Unknown'),
                'generated_at': self._get_current_timestamp()
            }
        }
    
    def _prepare_template_variables(self, form_data: Dict[str, Any]) -> Dict[str, Any]:
        """Prepare variables for template rendering.
        
        Args:
            form_data: Raw form data
            
        Returns:
            Processed template variables
        """
        template_vars = {}
        all_fields = self.config_manager.get_all_fields()
        
        for field in all_fields:
            field_name = field.get('name')
            field_type = field.get('type', 'text')
            
            value = form_data.get(field_name)
            if value is not None and str(value).strip():
                # Type-specific processing
                if field_type == 'number':
                    try:
                        # Format numbers with commas for display
                        numeric_value = float(value)
                        if numeric_value == int(numeric_value):
                            template_vars[field_name] = f"{int(numeric_value):,}"
                        else:
                            template_vars[field_name] = f"{numeric_value:,.2f}"
                    except (ValueError, TypeError):
                        template_vars[field_name] = str(value)
                else:
                    template_vars[field_name] = str(value).strip()
        
        return template_vars
    
    def get_available_templates(self) -> list[Dict[str, str]]:
        """Get list of available templates.
        
        Returns:
            List of template information dictionaries
        """
        return self.config_manager.get_available_templates()
    
    def get_template_preview(self, template_name: str) -> Dict[str, Any]:
        """Get template preview with sample data.
        
        Args:
            template_name: Name of template to preview
            
        Returns:
            Dictionary with preview HTML and template info
            
        Raises:
            TemplateNotFound: If template doesn't exist
        """
        if not self._template_exists(template_name):
            raise TemplateNotFound(f"Template '{template_name}' not found")
        
        # Create sample data
        sample_data = self._get_sample_data()
        
        try:
            template = self.jinja_env.get_template(template_name)
            preview_html = template.render(**sample_data)
        except Exception as e:
            raise RuntimeError(f"Template preview generation failed: {str(e)}")
        
        return {
            'html': preview_html,
            'template_name': template_name,
            'sample_data': sample_data,
            'description': self._get_template_description(template_name)
        }
    
    def _template_exists(self, template_name: str) -> bool:
        """Check if template file exists.
        
        Args:
            template_name: Name of template to check
            
        Returns:
            True if template exists, False otherwise
        """
        template_path = os.path.join(self.templates_dir, template_name)
        return os.path.isfile(template_path)
    
    def _get_sample_data(self) -> Dict[str, Any]:
        """Generate sample data for template preview.
        
        Returns:
            Dictionary with sample values for all fields
        """
        sample_data = {}
        all_fields = self.config_manager.get_all_fields()
        
        # Sample values for common fields
        sample_values = {
            'candidate_name': 'John Smith',
            'position': 'Senior Software Engineer',
            'salary': '120,000',
            'start_date': '2024-01-15',
            'company_name': 'TechCorp Inc.',
            'signing_bonus': '10,000',
            'reporting_manager': 'Jane Doe'
        }
        
        for field in all_fields:
            field_name = field.get('name')
            field_type = field.get('type', 'text')
            
            if field_name in sample_values:
                sample_data[field_name] = sample_values[field_name]
            else:
                # Generate generic sample based on type
                if field_type == 'number':
                    sample_data[field_name] = '1,000'
                elif field_type == 'date':
                    sample_data[field_name] = '2024-01-01'
                else:
                    sample_data[field_name] = f'Sample {field.get("label", field_name)}'
        
        return sample_data
    
    def _get_template_description(self, template_name: str) -> str:
        """Get description for template.
        
        Args:
            template_name: Name of template
            
        Returns:
            Template description or default message
        """
        available_templates = self.config_manager.get_available_templates()
        for template in available_templates:
            if template.get('name') == template_name:
                return template.get('description', 'No description available')
        return 'Template description not found'
    
    def _get_current_timestamp(self) -> str:
        """Get current timestamp as string.
        
        Returns:
            Current timestamp in ISO format
        """
        from datetime import datetime
        return datetime.now().isoformat()
    
    def validate_template_syntax(self, template_content: str) -> Dict[str, Any]:
        """Validate Jinja2 template syntax.
        
        Args:
            template_content: Template content to validate
            
        Returns:
            Dictionary with validation results
        """
        try:
            template = Template(template_content)
            # Try to render with sample data to check for variable issues
            sample_data = self._get_sample_data()
            template.render(**sample_data)
            
            return {
                'valid': True,
                'message': 'Template syntax is valid',
                'errors': []
            }
        except Exception as e:
            return {
                'valid': False,
                'message': 'Template syntax error',
                'errors': [str(e)]
            }
