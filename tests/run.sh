#!/usr/bin/env bash
set -euo pipefail
ulimit -c 0
mkdir -p .build/logs
for i in $(seq 0 86);do
 timeout 10 "${2:-.build/mock_loader}" "${1:-dist/JacketArmorLayer.dll}" "$i" >".build/logs/$i.log" 2>&1 || { cat ".build/logs/$i.log"; exit 1; }
 echo "PASS scenario $i"
done
echo "87/87 simulated scenarios passed (not tested in game)"
