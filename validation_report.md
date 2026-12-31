# Validation Report

## Summary
- **Dataset:** `Data/mock-input.json` (synthetic mock sensor data)
- **Script:** `Src/validate_interfaces.py`
- **Output Artifact:** `Data/validation_report.json`

## Test Results
| Test ID | Check | Expected | Observed | Result |
| :--- | :--- | :--- | :--- | :--- |
| T01 | Schema Validation | 0 errors | 0 errors | PASS (`True`) |
| T02 | Threshold Comparison | Numeric comparison | 13 breaches | PASS (`True`) |
| T03 | Artifact Generation | `validation_report.json` exists | `True` | PASS (`True`) |