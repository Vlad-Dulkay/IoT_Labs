#include "lib_adc.h"
#include "esp_log.h"
#include "esp_adc/adc_oneshot.h"

static const char *TAG = "lib_adc";

static adc_oneshot_unit_handle_t adc1_handle = NULL;

void lib_adc_init(void)
{
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id  = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    adc_oneshot_chan_cfg_t chan_config = {
        .atten    = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_3, &chan_config));

    ESP_LOGI(TAG, "ADC initialized: ADC1 Channel 3 (GPIO4)");
}

int lib_adc_get(void)
{
    int adc_raw = 0;
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_3, &adc_raw));
    ESP_LOGI(TAG, "LDR raw=%d", adc_raw);
    return adc_raw;
}

int lib_adc_get_light_mode(int adc_raw)
{
    if (adc_raw > LIGHT_THRESHOLD_BRIGHT) {
        return LIGHT_MODE_BRIGHT;
    } else if (adc_raw > LIGHT_THRESHOLD_DARK) {
        return LIGHT_MODE_NORMAL;
    } else {
        return LIGHT_MODE_DARK;
    }
}