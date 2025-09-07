#include <stdlib.h>
#include <locale.h>
#include <gio/gio.h>
#include <gudev/gudev.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <vulkan/vulkan.h>

static const char *validation_layer = "VK_LAYER_KHRONOS_validation";

static void
destroyInstance (VkInstance instance)
{
	vkDestroyInstance(instance, NULL);
}
G_DEFINE_AUTO_CLEANUP_FREE_FUNC(VkInstance, destroyInstance, NULL);

static int
has_validation_layer (void)
{
	g_autofree VkLayerProperties* available_layers = NULL;
    uint32_t layer_count = 0;

    vkEnumerateInstanceLayerProperties(&layer_count, NULL);

    available_layers = g_malloc(sizeof(VkLayerProperties) * layer_count);

    vkEnumerateInstanceLayerProperties(&layer_count, available_layers);

    for (uint32_t i = 0; i < layer_count; ++i) {
    	if (!strcmp(available_layers[i].layerName, validation_layer))
    		return 1;
    }

    return 0;

}

static int
check_vulkan_device (guint64 vendor_id,
	                 guint64 device_id)
{
	g_auto(VkInstance) instance = NULL;
    VkApplicationInfo app_info;
	VkInstanceCreateInfo create_info;
	g_autofree VkPhysicalDevice *devices = NULL;
	uint32_t device_count = 0;
	VkPhysicalDeviceProperties device_properties;

    memset(&app_info, 0, sizeof(app_info));
    memset(&create_info, 0, sizeof(create_info));

    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.apiVersion = VK_API_VERSION_1_0;

	create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	create_info.pApplicationInfo = &app_info;
	create_info.enabledExtensionCount = 0;
	create_info.enabledLayerCount = 0;

	if (has_validation_layer ()) {
		create_info.enabledLayerCount = 1;
		create_info.ppEnabledLayerNames = &validation_layer;
	}

	VkResult result = vkCreateInstance (&create_info, NULL, &instance);
	if (result != VK_SUCCESS) {
		g_printerr ("Failed to create a vulkan instance (%i)\n", result);
	    return 0;
	}

	vkEnumeratePhysicalDevices (instance, &device_count, NULL);

	if (device_count > 0) {
		devices = g_malloc (sizeof(VkPhysicalDevice) * device_count);
		vkEnumeratePhysicalDevices (instance, &device_count, devices);

		for (uint32_t i = 0; i < device_count; ++i) {
			vkGetPhysicalDeviceProperties (devices[i], &device_properties);

			if (device_properties.vendorID == vendor_id && device_properties.deviceID == device_id) {
				if (device_properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
					return 1;
				else
					return 0;
			}
		}
	}

    return 0;
}

int main (int argc, char **argv)
{
	const char *vendor, *device;
	guint64 vendor_id, device_id;
	g_autoptr(GOptionContext) option_context = NULL;
	g_autoptr(GError) error = NULL;

	setlocale (LC_ALL, "");
	option_context = g_option_context_new ("");

	if (!g_option_context_parse (option_context, &argc, &argv, &error)) {
		g_printerr ("Failed to parse arguments: %s\n", error->message);
		return EXIT_FAILURE;
	}

	if (argc < 3) {
		g_printerr ("%s\n", g_option_context_get_help (option_context, TRUE, NULL));
		return EXIT_FAILURE;
	}
	vendor = argv[1];
	device = argv[2];

	if (!strncmp (vendor, "0x", 2))
		vendor += 2;

	if (!strncmp (device, "0x", 2))
		device += 2;

	if (!g_ascii_string_to_unsigned (vendor, 16, 0, 0xFFFF, &vendor_id, &error)) {
		g_printerr ("Failed to parse vendor id: %s\n", error->message);
		return EXIT_FAILURE;
	}

	if (!g_ascii_string_to_unsigned (device, 16, 0, 0xFFFF, &device_id, &error)) {
		g_printerr ("Failed to parse device id: %s\n", error->message);
		return EXIT_FAILURE;
	}

	if (check_vulkan_device (vendor_id, device_id))
		return EXIT_SUCCESS;

	return EXIT_FAILURE;
}