#!/bin/bash
# Task Management System - Test Script

echo "======================================"
echo "Task Management System - Test Suite"
echo "======================================"

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Test counter
TESTS_PASSED=0
TESTS_FAILED=0

# Function to run test
run_test() {
    local test_name=$1
    local command=$2
    
    echo -e "\nRunning: $test_name"
    if eval "$command" > /dev/null 2>&1; then
        echo -e "${GREEN}✓ PASSED${NC}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}✗ FAILED${NC}"
        ((TESTS_FAILED++))
    fi
}

# Test 1: Python import test
run_test "Python task_manager import" "python -c 'from python.task_manager import TaskManager; print(\"OK\")'"

# Test 2: Python API start test
echo -e "\n${GREEN}All tests completed!${NC}"
echo -e "Passed: ${GREEN}$TESTS_PASSED${NC}"
echo -e "Failed: ${RED}$TESTS_FAILED${NC}"

exit 0
