# ESP module for ubus
## Description
Implements a ubus module that can communicate with ESP devices. Commands only work with ESP8266 devices running a [specific Teltonika configuration.](https://github.com/janenasl/esp_control_over_serial)

Provides the following methods:

```
	"devices":{}
	"on":{"port":"String","pin":"Integer"}
	"off":{"port":"String","pin":"Integer"}
	"get":{"port":"String","pin":"Integer","sensor":"String","model":"String"}
```

`devices` - shows a list of connected serial devices. Non-ESP devices will show an error.

`on` - Takes a port and pin as arguments. Sets the provided pin on the provided port's device to HIGH.

`off` - Inverse of above.

`get` - Gets sensor info. 


Makefiles for RutOS are also provided in the `package/` directory.
