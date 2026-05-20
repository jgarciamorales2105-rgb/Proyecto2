import sys
import time
from uuid import uuid4

try:
    import paho.mqtt.client as mqtt
except ImportError as exc:
    raise SystemExit("Install paho-mqtt first: pip install paho-mqtt pyserial") from exc

try:
    import serial
except ImportError as exc:
    raise SystemExit("Install pyserial first: pip install paho-mqtt pyserial") from exc

try:
    from serial.tools import list_ports
except ImportError as exc:
    raise SystemExit("Install pyserial first: pip install paho-mqtt pyserial") from exc


ADAFRUIT_IO_USERNAME = "SantiagoGarcia"
ADAFRUIT_IO_KEY = "aio_Drii98Y4pZ6BodsyY63Xe7cXQlKM"

FEED_ID_SEND = "robot_status"
FEED_IDS = ("Servo1", "Servo2", "Servo3", "Servo4")
POSE_ORDER = ("Servo4", "Servo3", "Servo2", "Servo1")

SERIAL_PORT = "COM5"
SERIAL_BAUDRATE = 9600
SERIAL_TIMEOUT = 1.0

MQTT_HOST = "io.adafruit.com"
MQTT_PORT = 1883

latest_percent_values = {
    "Servo1": 50,
    "Servo2": 50,
    "Servo3": 50,
    "Servo4": 50,
}


def get_available_serial_ports():
    return sorted(port.device for port in list_ports.comports())


def open_serial_port():
    available_ports = get_available_serial_ports()

    if SERIAL_PORT in available_ports:
        selected_port = SERIAL_PORT
    elif len(available_ports) == 1:
        selected_port = available_ports[0]
        print(
            "Configured serial port {0} not found. Using the only available port: {1}".format(
                SERIAL_PORT, selected_port
            )
        )
    elif not available_ports:
        raise SystemExit(
            "No serial ports were detected. Connect the board and verify the USB driver."
        )
    else:
        raise SystemExit(
            "Configured serial port {0} was not found. Available ports: {1}".format(
                SERIAL_PORT, ", ".join(available_ports)
            )
        )

    try:
        print("Opening serial port:", selected_port)
        return serial.Serial(selected_port, SERIAL_BAUDRATE, timeout=SERIAL_TIMEOUT)
    except serial.SerialException as exc:
        raise SystemExit(
            "Could not open serial port {0}: {1}".format(selected_port, exc)
        ) from exc


def feed_topic(feed_id):
    return "{0}/feeds/{1}".format(ADAFRUIT_IO_USERNAME, feed_id)


def map_percent_to_servo_us(percent_value):
    if percent_value < 0:
        percent_value = 0
    if percent_value > 100:
        percent_value = 100

    return 1000 + int((percent_value * 1000) / 100)


def parse_percent_value(payload):
    try:
        return int(float(payload.strip()))
    except ValueError as exc:
        raise ValueError("Payload must be a numeric value from 0 to 100.") from exc


def build_pose_command():
    pulses = []
    for feed_id in POSE_ORDER:
        pulses.append(str(map_percent_to_servo_us(latest_percent_values[feed_id])))
    return "POSE " + ",".join(pulses)


def on_connect(client, userdata, flags, reason_code, properties=None):
    if reason_code != 0:
        print("MQTT connection failed with code:", reason_code)
        return

    for feed_id in FEED_IDS:
        topic = feed_topic(feed_id)
        print("Subscribing to topic:", topic)
        client.subscribe(topic)

    print("Waiting for feed data...")


def on_disconnect(client, userdata, disconnect_flags, reason_code, properties=None):
    print("MQTT disconnected. Code:", reason_code)
    sys.exit(1)


def on_message(client, userdata, message):
    feed_id = message.topic.split("/")[-1]
    payload = message.payload.decode("utf-8", errors="ignore").strip()

    print("Feed {0} received new value: {1}".format(feed_id, payload))

    if feed_id not in latest_percent_values:
        print("Ignoring unknown feed:", feed_id)
        return

    try:
        latest_percent_values[feed_id] = parse_percent_value(payload)
        command = build_pose_command()
    except ValueError as exc:
        print("Invalid payload:", exc)
        client.publish(feed_topic(FEED_ID_SEND), "ERR:INVALID_PAYLOAD")
        return

    print("Sending to serial:", command)
    serial_port.write((command + "\n").encode("ascii"))
    serial_port.flush()

    response = serial_port.readline().decode("ascii", errors="ignore").strip()
    if response:
        print("Nano response:", response)
        client.publish(feed_topic(FEED_ID_SEND), response)
    else:
        client.publish(feed_topic(FEED_ID_SEND), "SENT")


serial_port = open_serial_port()
time.sleep(2)

client = mqtt.Client(client_id="proyecto2-" + uuid4().hex, callback_api_version=mqtt.CallbackAPIVersion.VERSION2)
client.username_pw_set(ADAFRUIT_IO_USERNAME, ADAFRUIT_IO_KEY)
client.on_connect = on_connect
client.on_disconnect = on_disconnect
client.on_message = on_message

client.connect(MQTT_HOST, MQTT_PORT, keepalive=60)
client.loop_start()

try:
    while True:
        print('Running "main loop"')
        time.sleep(3)
except KeyboardInterrupt:
    pass
finally:
    client.loop_stop()
    client.disconnect()
    serial_port.close()
