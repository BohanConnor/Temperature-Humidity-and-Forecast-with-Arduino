
import requests
import serial
import time


# Arduino's port
arduino = serial.Serial("COM5", 9600, timeout=2)

time.sleep(2)

#MIT coordinates
LATITUDE = 42.3601
LONGITUDE = -71.0942

URL = "https://api.open-meteo.com/v1/forecast"

params = {
    "latitude": LATITUDE,
    "longitude": LONGITUDE,
    "daily": (
        "weather_code,"
        "temperature_2m_max,"
        "temperature_2m_min,"
        "precipitation_probability_max"
    ),
    "temperature_unit": "fahrenheit",
    "timezone": "America/Los_Angeles",
    "forecast_days": 1
}


def weather_description(code):

    descriptions = {
        0: "Clear",
        1: "Mostly clear",
        2: "Partly cloudy",
        3: "Overcast",
        45: "Foggy",
        48: "Foggy",
        51: "Drizzle",
        53: "Drizzle",
        55: "Drizzle",
        61: "Rain",
        63: "Rain",
        65: "Heavy rain",
        71: "Snow",
        73: "Snow",
        75: "Heavy snow",
        77: "Snow grains",
        80: "Showers",
        81: "Showers",
        82: "Heavy showers",
        85: "Snow showers",
        86: "Snow showers",
        95: "Thunderstorm",
        96: "Thunderstorm",
        99: "Thunderstorm"
    }

    return descriptions.get(code, "Unknown")



def get_weather():

    response = requests.get(URL, params=params, timeout=15)
    response.raise_for_status()

    data = response.json()

    daily = data["daily"]

    weather_code = daily["weather_code"][0]

    high = daily["temperature_2m_max"][0]
    low = daily["temperature_2m_min"][0]

    rain = daily["precipitation_probability_max"][0]

    conditions = weather_description(weather_code)

    if rain is None:
        rain = -1

    high = round(high)
    low = round(low)

    print("-----------------------------")
    print("WEATHER FORECAST")
    print("Conditions:", conditions)
    print("High:", high, "F")
    print("Low:", low, "F")
    print("Rain Chance:", rain, "%")
    print("-----------------------------")

    message = f"WX,{conditions},{high},{low},{rain}\n"

    arduino.write(message.encode("utf-8"))

    print("Weather sent to Arduino!")



while True:

    try:
        get_weather()

    except Exception as error:
        print("Error retrieving weather:", error)

    # Update every 15 minutes
    time.sleep(900)
# Press Ctrl+C to stop the program