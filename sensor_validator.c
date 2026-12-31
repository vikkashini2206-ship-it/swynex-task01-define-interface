#include <stdio.h>
#include <string.h>

typedef enum {
    SENSOR_UNKNOWN = 0,
    SENSOR_VOLTAGE,      /* Unit: V (volts) */
    SENSOR_CURRENT,      /* Unit: A (amperes) */
    SENSOR_TEMPERATURE   /* Unit: degC (Celsius) */
} SensorType;

typedef struct {
    char sample_id[24];
    char timestamp[32];
    SensorType sensor;
    int has_value;
    double value;
    double threshold;
    char status[16];
} SensorSample;

static const char* sensor_unit(SensorType s) {
    switch (s) {
        case SENSOR_VOLTAGE:     return "V";
        case SENSOR_CURRENT:     return "A";
        case SENSOR_TEMPERATURE: return "degC";
        default:                 return "UNKNOWN";
    }
}

static const char* sensor_name(SensorType s) {
    switch (s) {
        case SENSOR_VOLTAGE:     return "voltage";
        case SENSOR_CURRENT:     return "current";
        case SENSOR_TEMPERATURE: return "temperature";
        default:                 return "unknown";
    }
}

static void validate_sample(const char *case_name, const SensorSample *pkt) {
    printf("[%s] id=%s sensor=%s", case_name,
           pkt->sample_id[0] ? pkt->sample_id : "<MISSING>",
           sensor_name(pkt->sensor));

    if (pkt->sample_id[0] == '\0' || pkt->timestamp[0] == '\0' || !pkt->has_value) {
        printf(" -> FAIL (missing required field; not silently replaced)\n");
        return;
    }
    if (pkt->sensor == SENSOR_UNKNOWN) {
        printf(" -> FAIL (unsupported sensor interface)\n");
        return;
    }
    if (pkt->threshold <= 0.0) {
        printf(" -> FAIL (constraint violation: threshold must be > 0)\n");
        return;
    }
    if (pkt->value < 0.0) {
        printf(" -> FAIL (constraint violation: value=%.2f %s < 0)\n",
               pkt->value, sensor_unit(pkt->sensor));
        return;
    }

    const char *alert = (pkt->value > pkt->threshold) ? "THRESHOLD_EXCEEDED" : "NOMINAL";
    printf(" -> PASS (value=%.2f %s, threshold=%.2f %s, state=%s, status=%s)\n",
           pkt->value, sensor_unit(pkt->sensor),
           pkt->threshold, sensor_unit(pkt->sensor),
           alert, pkt->status);
}

int main(void) {
    printf("=== Swynex Task 01: Virtual Sensor Interface Validation ===\n");
    printf("Interface fields: sample_id, timestamp, sensor, value, threshold, status\n\n");

    /* 1. Normal case (matches SAMPLE-0001 from mock-input.json) */
    SensorSample normal_case = {
        "SAMPLE-0001", "2026-01-01T08:00:00Z", SENSOR_VOLTAGE,
        1, 42.0, 60.0, "open"
    };

    /* 2. Missing / empty-input case */
    SensorSample missing_case = {
        "SAMPLE-0002", "2026-01-01T09:00:00Z", SENSOR_CURRENT,
        0, 0.0, 57.0, "open"
    };

    /* 3. Constraint-violation case (negative sensor value) */
    SensorSample violation_case = {
        "SAMPLE-0025", "2026-01-02T08:00:00Z", SENSOR_TEMPERATURE,
        1, -15.0, 55.0, "pending"
    };

    validate_sample("NORMAL", &normal_case);
    validate_sample("MISSING_INPUT", &missing_case);
    validate_sample("CONSTRAINT_VIOLATION", &violation_case);

    return 0;
}