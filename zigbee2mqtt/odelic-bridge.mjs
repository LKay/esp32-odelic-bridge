// Zigbee2MQTT external converter for the ODELIC Zigbee Bridge. Without it Zigbee2MQTT generates a definition with
// effects and power-on behaviour that this bridge does not have, and none of its diagnostics. See README.md.
import * as exposes from "zigbee-herdsman-converters/lib/exposes";
import {light} from "zigbee-herdsman-converters/lib/modernExtend";

const e = exposes.presets;
const ea = exposes.access;

const lightState = {
    cluster: "genOnOff",
    type: ["attributeReport", "readResponse"],
    convert: (model, msg) => (msg.data.onOff === undefined ? {} : {light_state: msg.data.onOff === 1}),
};

// The bridge keeps the chip in ProductCode and its web page's address in ProductURL.
const info = {
    cluster: "genBasic",
    type: ["attributeReport", "readResponse"],
    convert: (model, msg) => {
        const result = {};
        if (msg.data.productCode) result.board = String(msg.data.productCode).trim();
        if (msg.data.productUrl) result.web_ui = String(msg.data.productUrl).trim();
        return result;
    },
};

const readInfo = {
    key: ["board", "web_ui"],
    convertGet: async (entity) => {
        await entity.read("genBasic", ["productCode", "productUrl"]);
    },
};

export default {
    zigbeeModel: ["ODELIC Zigbee Bridge"],
    model: "ODELIC-ZB",
    vendor: "ESP32",
    description: "ODELIC Zigbee Bridge",
    // The range of the firmware: 6500 K to 2700 K.
    extend: [
        light({
            colorTemp: {range: [154, 370], startup: false},
            effect: false,
            powerOnBehavior: false,
            configureReporting: true,
        }),
    ],
    fromZigbee: [lightState, info],
    toZigbee: [readInfo],
    exposes: [
        // Home Assistant device class "light": it shows On / Off (set below).
        e.binary("light_state", ea.STATE, true, false).withLabel("Light state"),
        e.text("board", ea.STATE_GET).withLabel("Board").withCategory("diagnostic"),
        e.text("web_ui", ea.STATE_GET).withLabel("Web UI").withCategory("diagnostic"),
    ],
    configure: async (device) => {
        const endpoint = device.getEndpoint(1);
        await endpoint.read("genOnOff", ["onOff"]);
        await endpoint.read("genBasic", ["productCode", "productUrl"]);
    },
    meta: {
        overrideHaDiscoveryPayload: (payload) => {
            if (payload.schema === "json") payload.name = "Light";
            if (payload.value_template?.includes('"light_state"')) payload.device_class = "light";
            if (payload.value_template?.includes('"board"')) payload.icon = "mdi:chip";
            if (payload.value_template?.includes('"web_ui"')) payload.icon = "mdi:web";
        },
    },
};
