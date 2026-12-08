#include <stdlib.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>

static const struct device *const tmp1075 = DEVICE_DT_GET(DT_NODELABEL(tmp1075));
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
	if (!device_is_ready(tmp1075)) {
		printk("TMP1075 not ready - check wiring and address 0x48\n");
		return 0;
	}

	if (gpio_is_ready_dt(&led)) {
		gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	}

	while (1) {
		struct sensor_value temp;
		int rc = sensor_sample_fetch(tmp1075);

		if (rc == 0) {
			rc = sensor_channel_get(tmp1075, SENSOR_CHAN_AMBIENT_TEMP, &temp);
		}

		if (rc != 0) {
			printk("TMP1075 read failed: %d\n", rc);
		} else {
			/* val1 and val2 carry the same sign; print as +/-XX.XXX C */
			int milli = (int)sensor_value_to_milli(&temp);

			printk("Temperature: %s%d.%03d C\n", milli < 0 ? "-" : "",
			       abs(milli) / 1000, abs(milli) % 1000);
		}

		gpio_pin_toggle_dt(&led);
		k_sleep(K_SECONDS(1));
	}

	return 0;
}
