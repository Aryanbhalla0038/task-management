"""
Task Management System - Configuration
Development and deployment configuration settings
"""

import os
from datetime import timedelta

# Base configuration
class Config:
    """Base configuration"""
    # Flask
    FLASK_ENV = 'development'
    DEBUG = False
    
    # Database
    DATABASE_PATH = os.getenv('DB_PATH', 'tasks.db')
    
    # API
    API_TITLE = 'Task Management System API'
    API_VERSION = '1.0.0'
    
    # Security
    JSON_SORT_KEYS = False
    JSONIFY_PRETTYPRINT_REGULAR = True


class DevelopmentConfig(Config):
    """Development configuration"""
    DEBUG = True
    FLASK_ENV = 'development'
    TESTING = False


class ProductionConfig(Config):
    """Production configuration"""
    DEBUG = False
    FLASK_ENV = 'production'
    TESTING = False


class TestingConfig(Config):
    """Testing configuration"""
    DEBUG = True
    TESTING = True
    DATABASE_PATH = ':memory:'  # Use in-memory database for tests


# Configuration dictionary
config = {
    'development': DevelopmentConfig,
    'production': ProductionConfig,
    'testing': TestingConfig,
    'default': DevelopmentConfig
}


def get_config(env=None):
    """Get configuration object based on environment"""
    if env is None:
        env = os.getenv('FLASK_ENV', 'development')
    return config.get(env, config['default'])
