import streamlit as st
import requests
from streamlit_autorefresh import st_autorefresh
CHANNEL_ID = "3603508"
READ_API_KEY = "WQ2A4HCPOZJWIW0A"
THINGSPEAK_URL = (
    f"https://api.thingspeak.com/channels/"
    f"{3603508}/feeds/last.json"
)
st.set_page_config(
    page_title="SmartPark Lite",
    page_icon="🚗",
    layout="wide"
)
st_autorefresh(interval=15000, key="refresh")
st.markdown("""
<style>
.stApp {
    background-color: #08111f;
    color: white;
}
.title {
    text-align: center;
    font-size: 38px;
    font-weight: bold;
    color: #00d9ff;
    margin-bottom: 5px;
}
.subtitle {
    text-align: center;
    color: #aab8cc;
    font-size: 16px;
    margin-bottom: 35px;
}
.parking-card {
    background: #111f33;
    border: 1px solid #263b55;
    border-radius: 18px;
    padding: 30px 15px;
    text-align: center;
    min-height: 210px;
}
.indicator {
    width: 25px;
    height: 25px;
    border-radius: 50%;
    margin: 18px auto;
}
.blue {
    background: #168cff;
    box-shadow: 0 0 12px #168cff,
                0 0 30px #168cff;
}
.green {
    background: #00e676;
    box-shadow: 0 0 12px #00e676,
                0 0 30px #00e676;
}
.red {
    background: #ff3b4e;
    box-shadow: 0 0 12px #ff3b4e,
                0 0 30px #ff3b4e;
}
.grey {
    background: #657080;
    box-shadow: 0 0 8px #657080;
}
.status {
    font-size: 23px;
    font-weight: bold;
}
.small {
    color: #aab8cc;
    font-size: 14px;
}
</style>
""", unsafe_allow_html=True)
st.markdown(
    '<div class="title">SMARTPARK LITE</div>',
    unsafe_allow_html=True
)
st.markdown(
    '<div class="subtitle">'
    'IoT-Based Smart Parking and Vehicle Monitoring System'
    '</div>',
    unsafe_allow_html=True
)
def get_data():
    try:
        params = {}
        if READ_API_KEY and READ_API_KEY != "YOUR_READ_API_KEY":
            params["api_key"] = READ_API_KEY
        response = requests.get(
            THINGSPEAK_URL,
            params=params,
            timeout=10
        )
        response.raise_for_status()
        data = response.json()
        slot1 = int(data.get("field1") or 0)
        slot2 = int(data.get("field2") or 0)
        # Field 4: Gate status
        gate = int(data.get("field4") or 0)
        return slot1, slot2, gate, data.get("created_at"), None
    except Exception as error:
        return None, None, None, None, str(error)
slot1, slot2, gate, updated_at, error = get_data()
if error:
    st.error("Unable to connect to ThingSpeak.")
    st.write("Check your internet connection and API key.")
    st.caption(error)
elif updated_at is None:
    st.warning("No parking data available yet.")
else:
    available = 2 - slot1 - slot2
    col1, col2 = st.columns(2)
    with col1:
        if slot1 == 1:
            indicator = "blue"
            status = "OCCUPIED"
            description = "Vehicle Parked"
        else:
            indicator = "grey"
            status = "VACANT"
            description = "No Vehicle"
        st.markdown(f"""
        <div class="parking-card">
            <h2> PARKING SLOT 1 </h2>
            <div class="indicator {indicator}"></div>
            <div class="status">{status}</div>
            <div class="small">{description}</div>
        </div>
        """, unsafe_allow_html=True)
    with col2:
        if slot2 == 1:
            indicator = "green"
            status = "OCCUPIED"
            description = "Vehicle Parked"
        else:
            indicator = "grey"
            status = "VACANT"
            description = "No Vehicle"
        st.markdown(f"""
        <div class="parking-card">
            <h2> PARKING SLOT 2 </h2>
            <div class="indicator {indicator}"></div>
            <div class="status">{status}</div>
            <div class="small">{description}</div>
        </div>
        """, unsafe_allow_html=True)
    st.markdown("<br>", unsafe_allow_html=True)
    if gate == 1:
        gate_color = "green"
        gate_status = "OPEN"
    else:
        gate_color = "red"
        gate_status = "CLOSED"
    st.markdown(f"""
    <div class="parking-card">
        <h2> AUTOMATIC GATE </h2>
        <div class="indicator {gate_color}"></div>
        <div class="status">{gate_status}</div>
        <div class="small">Ultrasonic Sensor + Servo Motor</div>
    </div>
    """, unsafe_allow_html=True)
    st.markdown("<br>", unsafe_allow_html=True)
    st.subheader("Parking Summary")
    a, b, c = st.columns(3)
    a.metric("Total Slots", 2)
    b.metric("Occupied Slots", slot1 + slot2)
    c.metric("Available Slots", available)
    st.caption(f"Last ThingSpeak update: {updated_at}")
st.markdown("---")
st.caption("SMARTPARK LITE | ESP32 • IoT • ThingSpeak • Python")