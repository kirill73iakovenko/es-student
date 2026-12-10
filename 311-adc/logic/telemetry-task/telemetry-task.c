#include "telemetry-task.h"

#include "platform/platform.h"
#include "systime/systime.h"

static telemetry_state_t telemetry_state;
static telemetry_task_callback_t callback;
static uint32_t telemetry_period_ms;
static bool first_record;
static uint64_t last_record_us;

void telemetry_task_init(telemetry_task_callback_t on_record){
    telemetry_state = TELEMETRY_STATE_IDLE;
    callback = on_record;
    first_record = false;
}

bool telemetry_task_start(uint32_t period_ms){
    if (period_ms < 10) {
        return false;
    }

    telemetry_period_ms = period_ms;
    first_record = true;
    telemetry_state = TELEMETRY_STATE_RUN;

    return true;
}

void telemetry_task_stop(void){
    telemetry_state = TELEMETRY_STATE_IDLE;
}

void telemetry_task_handle(void){
    switch(telemetry_state){
    case TELEMETRY_STATE_IDLE:
        break;
    
    case TELEMETRY_STATE_RUN: {

         if (first_record ||
            systime_period_elapsed(
                &last_record_us,
                (uint64_t)telemetry_period_ms * 1000u)) {

            telemetry_record_t record;

            record.time_us = systime_us();
            record.voltage_v = platform_voltage_read();
            record.temp_c = platform_temp_read();

            if (first_record) {
                last_record_us = record.time_us;
                first_record = false;
            }

            if (callback) {
                callback(&record);
            }
        }

        break;
    }
    } 
}  

telemetry_state_t telemetry_task_get_state(void){
    return telemetry_state;
}

uint32_t telemetry_task_get_period_ms(void){
    return telemetry_period_ms;
}

