#ifndef WEB_UI_H
#define WEB_UI_H

// HTML page for rover control
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>RoverOS Control</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        body {
            font-family: Arial, sans-serif;
            background: #1a1a1a;
            color: #fff;
            padding: 20px;
            display: flex;
            flex-direction: column;
            align-items: center;
            min-height: 100vh;
        }
        h1 {
            margin-bottom: 20px;
            color: #4CAF50;
        }
        #stream-container {
            width: 100%;
            max-width: 640px;
            background: #000;
            border: 2px solid #333;
            border-radius: 8px;
            overflow: hidden;
            margin-bottom: 20px;
        }
        #stream {
            width: 100%;
            height: auto;
            display: block;
        }
        .controls {
            display: grid;
            grid-template-columns: repeat(3, 100px);
            grid-template-rows: repeat(3, 100px);
            gap: 10px;
            margin-bottom: 20px;
        }
        button {
            background: #4CAF50;
            border: none;
            border-radius: 8px;
            color: white;
            font-size: 18px;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.2s;
            box-shadow: 0 4px 6px rgba(0,0,0,0.3);
        }
        button:hover {
            background: #45a049;
            transform: translateY(-2px);
            box-shadow: 0 6px 8px rgba(0,0,0,0.4);
        }
        button:active {
            background: #3d8b40;
            transform: translateY(0);
            box-shadow: 0 2px 4px rgba(0,0,0,0.2);
        }
        #btnForward { grid-column: 2; grid-row: 1; }
        #btnLeft { grid-column: 1; grid-row: 2; }
        #btnStop { grid-column: 2; grid-row: 2; background: #f44336; }
        #btnStop:hover { background: #da190b; }
        #btnStop:active { background: #c41400; }
        #btnRight { grid-column: 3; grid-row: 2; }
        #btnReverse { grid-column: 2; grid-row: 3; }
        .status {
            background: #333;
            padding: 15px;
            border-radius: 8px;
            width: 100%;
            max-width: 640px;
            margin-bottom: 20px;
        }
        .status-item {
            display: flex;
            justify-content: space-between;
            margin: 5px 0;
        }
        .status-label {
            color: #999;
        }
        .status-value {
            color: #4CAF50;
            font-weight: bold;
        }
        #lastCommand {
            color: #fff;
            font-family: monospace;
        }
        .info {
            color: #666;
            font-size: 12px;
            text-align: center;
            margin-top: 20px;
        }
    </style>
</head>
<body>
    <h1>🤖 RoverOS Control Panel</h1>
    
    <div id="stream-container">
        <img id="stream" src="/stream" alt="Camera Stream">
    </div>

    <div class="status">
        <div class="status-item">
            <span class="status-label">Last Command:</span>
            <span class="status-value" id="lastCommand">NONE</span>
        </div>
        <div class="status-item">
            <span class="status-label">Connection:</span>
            <span class="status-value" id="connectionStatus">ACTIVE</span>
        </div>
    </div>
    
    <div class="controls">
        <button id="btnForward" onmousedown="sendCommand('forward')" onmouseup="sendCommand('stop')" ontouchstart="sendCommand('forward')" ontouchend="sendCommand('stop')">
            ▲<br>FWD
        </button>
        <button id="btnLeft" onmousedown="sendCommand('left')" onmouseup="sendCommand('stop')" ontouchstart="sendCommand('left')" ontouchend="sendCommand('stop')">
            ◄<br>LEFT
        </button>
        <button id="btnStop" onclick="sendCommand('stop')">
            ■<br>STOP
        </button>
        <button id="btnRight" onmousedown="sendCommand('right')" onmouseup="sendCommand('stop')" ontouchstart="sendCommand('right')" ontouchend="sendCommand('stop')">
            ►<br>RIGHT
        </button>
        <button id="btnReverse" onmousedown="sendCommand('reverse')" onmouseup="sendCommand('stop')" ontouchstart="sendCommand('reverse')" ontouchend="sendCommand('stop')">
            ▼<br>REV
        </button>
    </div>

    <div class="info">
        RoverOS Phase 1 - ESP32-CAM Wi-Fi Rover<br>
        Touch and hold buttons to move, release to stop
    </div>

    <script>
        function sendCommand(cmd) {
            fetch('/' + cmd, { method: 'POST' })
                .then(response => {
                    if (response.ok) {
                        document.getElementById('lastCommand').textContent = cmd.toUpperCase();
                        document.getElementById('connectionStatus').textContent = 'ACTIVE';
                    } else {
                        document.getElementById('connectionStatus').textContent = 'ERROR';
                    }
                })
                .catch(error => {
                    console.error('Command failed:', error);
                    document.getElementById('connectionStatus').textContent = 'OFFLINE';
                });
        }

        // Keyboard controls
        document.addEventListener('keydown', function(e) {
            switch(e.key) {
                case 'ArrowUp':
                case 'w':
                case 'W':
                    e.preventDefault();
                    sendCommand('forward');
                    break;
                case 'ArrowDown':
                case 's':
                case 'S':
                    e.preventDefault();
                    sendCommand('reverse');
                    break;
                case 'ArrowLeft':
                case 'a':
                case 'A':
                    e.preventDefault();
                    sendCommand('left');
                    break;
                case 'ArrowRight':
                case 'd':
                case 'D':
                    e.preventDefault();
                    sendCommand('right');
                    break;
                case ' ':
                    e.preventDefault();
                    sendCommand('stop');
                    break;
            }
        });

        document.addEventListener('keyup', function(e) {
            if (['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'w', 'W', 'a', 'A', 's', 'S', 'd', 'D'].includes(e.key)) {
                e.preventDefault();
                sendCommand('stop');
            }
        });

        // Check stream periodically
        setInterval(function() {
            var img = document.getElementById('stream');
            if (img.complete && img.naturalHeight === 0) {
                document.getElementById('connectionStatus').textContent = 'STREAM ERROR';
            }
        }, 5000);
    </script>
</body>
</html>
)rawliteral";

#endif // WEB_UI_H
