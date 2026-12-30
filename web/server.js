const express = require('express');
const app = express();
const http = require('http').Server(app);
const io = require('socket.io')(http);
const { SerialPort } = require('serialport');

// CRITICAL: Change 'COM3' to your actual Arduino Port found in Arduino IDE
const arduinoPort = new SerialPort({ path: 'COM3', baudRate: 9600 });

app.get('/', (req, res) => {
    res.sendFile(__dirname + '/index.html');
});

io.on('connection', (socket) => {
    console.log('Mobile/Web client connected');
    socket.on('move', (data) => {
        arduinoPort.write(data);
        console.log("Relaying Command: " + data);
    });
});

// Listen on port 3000 and 0.0.0.0 (allows other devices to connect)
http.listen(3000, '0.0.0.0', () => {
    console.log('Server is running on port 3000');
});