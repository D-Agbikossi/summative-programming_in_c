#!/bin/bash


SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

source "$SCRIPT_DIR/config.sh"
source "$SCRIPT_DIR/file_io.sh"
source "$SCRIPT_DIR/monitoring.sh"
source "$SCRIPT_DIR/thresholds.sh"
source "$SCRIPT_DIR/menu.sh"

check_commands() {
    local missing_commands=()
    
    for cmd in top free df ps; do
        if ! command -v "$cmd" &> /dev/null; then
            missing_commands+=("$cmd")
        fi
    done
    
    if [ ${#missing_commands[@]} -gt 0 ]; then
        echo "ERROR: Missing required commands: ${missing_commands[*]}" >&2
        echo "Please install the missing utilities and try again." >&2
        log_message "ERROR: Missing commands: ${missing_commands[*]}"
        exit 1
    fi
}

main() {
    check_commands
    
    load_thresholds
    
    log_message "System monitor script started"
    
    while true; do
        display_menu
        read -r choice
        
        case "$choice" in
            1)
                display_system_status
                echo ""
                read -p "Press Enter to continue..."
                ;;
            2)
                set_thresholds
                ;;
            3)
                view_logs
                ;;
            4)
                clear_logs
                ;;
            5)
                continuous_monitoring
                ;;
            6)
                log_message "System monitor script exited"
                echo "Goodbye!"
                exit 0
                ;;
            *)
                echo "ERROR: Invalid option. Please select a number between 1 and 6."
                sleep 2
                ;;
        esac
    done
}

main
