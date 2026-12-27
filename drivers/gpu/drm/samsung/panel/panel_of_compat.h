/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Compatibility helpers for device tree GPIO parsing.
 *
 * of_get_named_gpio_flags() / of_get_gpio_flags() / of_gpio_count() were
 * removed from the kernel after 5.15; provide an equivalent helper based on
 * of_get_named_gpio() + of_parse_phandle_with_args() for the downstream
 * Samsung panel drivers.
 */
#ifndef __PANEL_OF_COMPAT_H__
#define __PANEL_OF_COMPAT_H__

#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/gpio.h>
#include <dt-bindings/gpio/gpio.h>

static inline int panel_of_get_named_gpio_flags(struct device_node *np,
					       const char *propname, int index,
					       unsigned int *flags)
{
	struct of_phandle_args args;
	int gpio;

	gpio = of_get_named_gpio(np, propname, index);

	if (flags) {
		*flags = 0;
		if (!of_parse_phandle_with_args(np, propname, "#gpio-cells",
						index, &args) &&
		    args.args_count >= 2)
			*flags = args.args[1];
	}

	return gpio;
}

static inline int panel_of_gpio_count(struct device_node *np)
{
	struct of_phandle_args args;

	if (!of_find_property(np, "gpios", NULL) &&
	    !of_find_property(np, "gpio", NULL))
		return 0;

	if (of_parse_phandle_with_args(np, "gpios", "#gpio-cells", 0, &args))
		return of_parse_phandle_with_args(np, "gpio", "#gpio-cells",
						  0, &args) ? 0 : 1;

	return 1;
}

#endif /* __PANEL_OF_COMPAT_H__ */
