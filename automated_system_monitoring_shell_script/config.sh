#!/bin/bash
# Persist thresholds and user settings here
CONFIG_FILE=".monitor_config"
LOG_FILE="system_monitor.log"

# Default cadence for continuous mode
MONITORING_INTERVAL=60

CPU_THRESHOLD=80
MEMORY_THRESHOLD=80
DISK_THRESHOLD=80

# Simple color palette for status output
RED='\033[0;31m'
YELLOW='\033[1;33m'
GREEN='\033[0;32m'
NC='\033[0m'

