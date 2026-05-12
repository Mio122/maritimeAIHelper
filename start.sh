#!/bin/bash

# Color definitions for output
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Helper functions for logging
log_info() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

log_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 1. Start MySQL
start_mysql() {
    log_info "Starting MySQL service..."
    if service mysql start; then
        log_info "MySQL started successfully."
        sleep 2 # Wait briefly for the service to initialize
    else
        log_error "Failed to start MySQL."
    fi
}

# 2. Start RabbitMQ
start_rabbitmq() {
    log_info "Starting RabbitMQ server (detached)..."
    # Start the node in the background
    if rabbitmq-server -detached; then
        log_info "RabbitMQ node started."
        sleep 3 # Wait for the node to be ready before starting the app
    else
        log_error "Failed to start RabbitMQ node."
    fi

    log_info "Starting RabbitMQ application..."
    # Start the application
    if rabbitmqctl start_app; then
        log_info "RabbitMQ application started successfully."
    else
        log_error "Failed to start RabbitMQ application."
    fi
}

# Main execution logic
log_info "=== Service Startup Script ==="

start_mysql
start_rabbitmq

log_info "=== All services started ==="
