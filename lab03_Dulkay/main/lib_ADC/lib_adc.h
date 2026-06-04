#ifndef LIB_ADC_H_
#define LIB_ADC_H_

void lib_adc_init(void);
int  lib_adc_get(void);
int  lib_adc_get_light_mode(int adc_raw);

#define LIGHT_THRESHOLD_BRIGHT   3800
#define LIGHT_THRESHOLD_DARK     2000

#define LIGHT_MODE_DARK     0
#define LIGHT_MODE_NORMAL   1
#define LIGHT_MODE_BRIGHT   2

#endif /* LIB_ADC_H_ */