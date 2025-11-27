#!/bin/bash


check_thresholds() {
    local cpu=$1
    local mem=$2
    local disk=$3
    
    compare_float() {
        local val1=$1
        local val2=$2
        if command -v bc &> /dev/null; then
            [ "$(echo "$val1 > $val2" | bc -l 2>/dev/null)" = "1" ]
        else
            # awk provides a lightweight fallback when bc is missing
            awk "BEGIN {exit !($val1 > $val2)}" 2>/dev/null
        fi
    }
    
    if compare_float "$cpu" "$CPU_THRESHOLD"; then
        local alert_msg="ALERT: CPU usage is ${cpu}% (threshold: ${CPU_THRESHOLD}%)"
        log_message "$alert_msg"
        echo -e "${RED}⚠️  $alert_msg${NC}"
    fi
    
    if compare_float "$mem" "$MEMORY_THRESHOLD"; then
        local alert_msg="ALERT: Memory usage is ${mem}% (threshold: ${MEMORY_THRESHOLD}%)"
        log_message "$alert_msg"
        echo -e "${RED}⚠️  $alert_msg${NC}"
    fi
    
    if [ "$disk" -gt "$DISK_THRESHOLD" ]; then
        local alert_msg="ALERT: Disk usage is ${disk}% (threshold: ${DISK_THRESHOLD}%)"
        log_message "$alert_msg"
        echo -e "${RED}⚠️  $alert_msg${NC}"
    fi
}

get_integer_input() {
    local prompt="$1"
    local min=$2
    local max=$3
    local current=$4
    
    # Keep prompting until the user supplies a valid integer
    while true; do
        read -p "$prompt (current: $current, press Enter to keep): " input
        
        if [ -z "$input" ]; then
            echo "$current"
            return
        fi
        
        if ! [[ "$input" =~ ^[0-9]+$ ]]; then
            echo "ERROR: Invalid input. Please enter a number between $min and $max." >&2
            continue
        fi
        
        if [ "$input" -lt "$min" ] || [ "$input" -gt "$max" ]; then
            echo "ERROR: Invalid input. Please enter a number between $min and $max." >&2
            continue
        fi
        
        echo "$input"
        return
    done
}

set_thresholds() {
    clear
    echo "=========================================="
    echo "     SET ALERT THRESHOLDS"
    echo "=========================================="
    echo ""
    echo "Current thresholds:"
    echo "  CPU:    ${CPU_THRESHOLD}%"
    echo "  Memory: ${MEMORY_THRESHOLD}%"
    echo "  Disk:   ${DISK_THRESHOLD}%"
    echo ""
    
    CPU_THRESHOLD=$(get_integer_input "Enter CPU threshold (0-100)" 0 100 "$CPU_THRESHOLD")
    MEMORY_THRESHOLD=$(get_integer_input "Enter Memory threshold (0-100)" 0 100 "$MEMORY_THRESHOLD")
    DISK_THRESHOLD=$(get_integer_input "Enter Disk threshold (0-100)" 0 100 "$DISK_THRESHOLD")
    
    # Save immediately so the next run picks up the new configuration
    save_thresholds
    
    log_message "Thresholds updated - CPU: ${CPU_THRESHOLD}%, Memory: ${MEMORY_THRESHOLD}%, Disk: ${DISK_THRESHOLD}%"
    
    echo ""
    echo "Thresholds updated successfully!"
    sleep 2
}

