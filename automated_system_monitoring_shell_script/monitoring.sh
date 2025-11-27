#!/bin/bash


get_cpu_usage() {
    local cpu_usage="0.0"
    
    if command -v top &> /dev/null; then
        cpu_usage=$(top -bn1 | grep -i "Cpu(s)" | head -1 | awk -F'[,%]' '{for(i=1;i<=NF;i++){if($i~/id/){gsub(/[^0-9.]/,"",$i);print 100-$i;exit}}}' 2>/dev/null)
        
        if [ -z "$cpu_usage" ] || ! [[ "$cpu_usage" =~ ^[0-9]+\.?[0-9]*$ ]]; then
            cpu_usage=$(top -bn1 | grep -i "Cpu(s)" | sed 's/.*, *\([0-9.]*\)%* *id.*/\1/' | awk '{printf "%.1f", 100 - $1}' 2>/dev/null)
        fi
    fi
    
    if [ -z "$cpu_usage" ] || ! [[ "$cpu_usage" =~ ^[0-9]+\.?[0-9]*$ ]]; then
        # Fall back to parsing /proc/stat when top output is unavailable
        if [ -f /proc/stat ]; then
            local cpu_line=$(grep "^cpu " /proc/stat | head -1)
            local user=$(echo "$cpu_line" | awk '{print $2}')
            local nice=$(echo "$cpu_line" | awk '{print $3}')
            local system=$(echo "$cpu_line" | awk '{print $4}')
            local idle=$(echo "$cpu_line" | awk '{print $5}')
            local iowait=$(echo "$cpu_line" | awk '{print $6}')
            local irq=$(echo "$cpu_line" | awk '{print $7}')
            local softirq=$(echo "$cpu_line" | awk '{print $8}')
            
            local total=$((user + nice + system + idle + iowait + irq + softirq))
            local used=$((user + nice + system + iowait + irq + softirq))
            
            if [ "$total" -gt 0 ]; then
                cpu_usage=$(awk "BEGIN {printf \"%.1f\", ($used * 100.0) / $total}")
            fi
        fi
    fi
    
    if [ -z "$cpu_usage" ] || ! [[ "$cpu_usage" =~ ^[0-9]+\.?[0-9]*$ ]]; then
        # As a last resort, approximate via load average versus core count
        local load=$(uptime 2>/dev/null | awk -F'load average:' '{print $2}' | awk '{print $1}' | sed 's/,//' | sed 's/^[[:space:]]*//')
        if [ -n "$load" ] && [[ "$load" =~ ^[0-9]+\.?[0-9]*$ ]]; then
            local cores=$(nproc 2>/dev/null || grep -c processor /proc/cpuinfo 2>/dev/null || echo 1)
            if command -v bc &> /dev/null; then
                cpu_usage=$(echo "scale=1; $load * 100 / $cores" | bc 2>/dev/null)
            else
                cpu_usage=$(awk "BEGIN {printf \"%.1f\", ($load * 100.0) / $cores}")
            fi
        fi
    fi
    
    if [ -z "$cpu_usage" ] || ! [[ "$cpu_usage" =~ ^[0-9]+\.?[0-9]*$ ]]; then
        cpu_usage="0.0"
        log_message "WARNING: Could not determine CPU usage accurately"
    fi
    
    echo "$cpu_usage"
}

get_memory_usage() {
    # free exposes used memory directly, so a single awk expression works
    local mem_usage=$(free | grep Mem | awk '{printf "%.1f", ($3/$2) * 100.0}')
    
    if [ -z "$mem_usage" ] || ! [[ "$mem_usage" =~ ^[0-9]+\.?[0-9]*$ ]]; then
        mem_usage="0.0"
        log_message "WARNING: Could not determine memory usage accurately"
    fi
    
    echo "$mem_usage"
}

get_disk_usage() {
    # Monitor the root filesystem which typically houses system services
    local disk_usage=$(df / | tail -n 1 | awk '{print $5}' | sed 's/%//')
    
    if [ -z "$disk_usage" ] || ! [[ "$disk_usage" =~ ^[0-9]+$ ]]; then
        disk_usage="0"
        log_message "WARNING: Could not determine disk usage accurately"
    fi
    
    echo "$disk_usage"
}

get_process_count() {
    local proc_count=$(ps aux 2>/dev/null | wc -l)
    proc_count=$((proc_count - 1))
    
    if [ -z "$proc_count" ] || ! [[ "$proc_count" =~ ^[0-9]+$ ]]; then
        proc_count="0"
        log_message "WARNING: Could not determine process count accurately"
    fi
    
    echo "$proc_count"
}

display_system_status() {
    clear
    echo "=========================================="
    echo "     SYSTEM MONITORING STATUS"
    echo "=========================================="
    echo ""
    
    local cpu_usage=$(get_cpu_usage)
    local mem_usage=$(get_memory_usage)
    local disk_usage=$(get_disk_usage)
    local proc_count=$(get_process_count)
    
    echo "CPU Usage:        ${cpu_usage}%"
    echo "Memory Usage:     ${mem_usage}%"
    echo "Disk Usage:       ${disk_usage}%"
    echo "Running Processes: ${proc_count}"
    echo ""
    echo "Current Thresholds:"
    echo "  CPU:    ${CPU_THRESHOLD}%"
    echo "  Memory: ${MEMORY_THRESHOLD}%"
    echo "  Disk:   ${DISK_THRESHOLD}%"
    echo ""
    echo "=========================================="
    
    # Record each snapshot so the operator can review history later
    log_message "Status check - CPU: ${cpu_usage}%, Memory: ${mem_usage}%, Disk: ${disk_usage}%, Processes: ${proc_count}"
    
    check_thresholds "$cpu_usage" "$mem_usage" "$disk_usage"
}

