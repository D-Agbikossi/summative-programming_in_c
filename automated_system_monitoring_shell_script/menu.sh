#!/bin/bash
display_menu() {
    clear
    echo "=========================================="
    echo "     AUTOMATED SYSTEM MONITOR"
    echo "=========================================="
    echo ""
    echo "1. View system status"
    echo "2. Set alert thresholds"
    echo "3. View logs"
    echo "4. Clear logs"
    echo "5. Start Continuous Monitoring"
    echo "6. Exit"
    echo ""
    echo -n "Select an option: "
}

continuous_monitoring() {
    clear
    echo "=========================================="
    echo "     CONTINUOUS MONITORING MODE"
    echo "=========================================="
    echo ""
    echo "Monitoring interval: ${MONITORING_INTERVAL} seconds"
    echo "Press Ctrl+C to stop"
    echo ""
    
    read -p "Enter monitoring interval in seconds (default: ${MONITORING_INTERVAL}): " input
    
    if [[ "$input" =~ ^[0-9]+$ ]] && [ "$input" -gt 0 ]; then
        MONITORING_INTERVAL=$input
    fi
    
    log_message "Continuous monitoring started with interval: ${MONITORING_INTERVAL} seconds"
    
    # Ensure we write an exit entry when the user cancels the loop
    trap 'log_message "Continuous monitoring stopped by user"; exit 0' INT TERM
    
    while true; do
        display_system_status
        echo ""
        echo "Next check in ${MONITORING_INTERVAL} seconds... (Press Ctrl+C to stop)"
        sleep "$MONITORING_INTERVAL"
    done
}

