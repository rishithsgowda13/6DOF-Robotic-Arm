const express = require('express');
const app = express();
const http = require('http').Server(app);
const io = require('socket.io')(http);
const { SerialPort } = require('serialport');

const port = Number(process.env.PORT) || 3000;
const serialPortPath = process.env.SERIAL_PORT || 'COM3';
const enableSerialBridge = process.env.ENABLE_SERIAL_BRIDGE === 'true';

let arduinoPort = null;
if (enableSerialBridge) {
    arduinoPort = new SerialPort({ path: serialPortPath, baudRate: 9600 });
    arduinoPort.on('error', (err) => {
        console.error(`SerialPort error on ${serialPortPath}:`, err.message);
    });
}

app.get('/', (req, res) => {
    res.sendFile(__dirname + '/index.html');
});

io.on('connection', (socket) => {
    console.log('Mobile/Web client connected');
    socket.on('move', (data) => {
        if (!arduinoPort || !arduinoPort.isOpen) {
            return;
        }
        arduinoPort.write(data);
        console.log('Relaying Command: ' + data);
    });
});

// Listen on configured port and 0.0.0.0 (allows other devices to connect)
http.listen(port, '0.0.0.0', () => {
    console.log(`Server is running on port ${port}`);
});
