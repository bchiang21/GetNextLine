#!/bin/bash

ARCH=$(uname -a)
CPU_PHYSICAL=$(grep "physical id" /proc/cpuinfo | sort -u | wc -l)
CPU_VIRTUAL=$(grep "^processor" /proc/cpuinfo | wc -l)

MEM_USED=$(free -m | awk '/Mem:/ {print $3}')
MEM_TOTAL=$(free -m | awk '/Mem:/ {print $2}')
MEM_PCT=$(awk "BEGIN {printf \"%.2f\", ($MEM_USED/$MEM_TOTAL)*100}")

DISK_USED=$(df -Bg / | awk 'NR==2 {print $3}' | sed 's/G//')
DISK_TOTAL=$(df -Bg / | awk 'NR==2 {print $2}' | sed 's/G//')
DISK_PCT=$(df / | awk 'NR==2 {print $5}')

CPU_LOAD=$(top -bn1 | grep "Cpu(s)" | awk '{printf "%.1f", $2 + $4}')

LAST_BOOT=$(who -b | awk '{print $3 " " $4}')

LVM_USE=$(lsblk | grep -q lvm && echo yes || echo no)

TCP_CONN=$(ss -tan | grep ESTAB | wc -l)

USER_LOG=$(users | wc -w)

IP_ADDR=$(hostname -I | awk '{print $1}')
MAC_ADDR=$(ip link show | awk '/ether/ {print $2}' | head -n1)

SUDO_CMD=$(journalctl _COMM=sudo | grep COMMAND | wc -l)

wall "
#Architecture: $ARCH
#CPU physical : $CPU_PHYSICAL
#vCPU : $CPU_VIRTUAL
#Memory Usage: ${MEM_USED}/${MEM_TOTAL}MB (${MEM_PCT}%)
#Disk Usage: ${DISK_USED}/${DISK_TOTAL}GB (${DISK_PCT})
#CPU load: ${CPU_LOAD}%
#Last boot: $LAST_BOOT
#LVM use: $LVM_USE
#Connections TCP : $TCP_CONN ESTABLISHED
#User log: $USER_LOG
#Network: IP $IP_ADDR ($MAC_ADDR)
#Sudo : $SUDO_CMD cmd
