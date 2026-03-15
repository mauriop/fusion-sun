#pragma once

const char* INDEX_HTML = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32-CAM Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { 
      font-family: 'Inter', -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; 
      text-align: center; 
      background-color: #0f172a; 
      color: #e2e8f0; 
      margin: 0; 
      padding: 0;
      min-height: 100vh;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
    }
    h1 { 
      color: #38bdf8; 
      font-weight: 600;
      letter-spacing: -0.025em;
      margin-bottom: 24px;
    }
    .wrapper {
      width: 100%;
      max-width: 640px;
      padding: 20px;
      box-sizing: border-box;
    }
    .card {
      background: #1e293b; 
      padding: 24px; 
      border-radius: 16px; 
      box-shadow: 0 10px 25px rgba(0,0,0,0.5), inset 0 1px 0 rgba(255,255,255,0.1); 
    }
    .video-container {
      position: relative;
      width: 100%;
      border-radius: 12px;
      overflow: hidden;
      box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.5);
      border: 1px solid #334155;
      background: #000;
      aspect-ratio: 4/3;
    }
    img { 
      width: 100%;
      height: 100%;
      object-fit: cover;
      display: block;
    }
    .controls {
      margin-top: 32px;
      padding-top: 24px;
      border-top: 1px solid #334155;
    }
    .slider-label {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 16px;
      font-size: 1.1rem;
      font-weight: 500;
    }
    .value-badge {
      background: #0ea5e9;
      color: white;
      padding: 4px 12px;
      border-radius: 9999px;
      font-size: 0.9rem;
      font-weight: 600;
    }
    input[type=range] { 
      -webkit-appearance: none;
      width: 100%; 
      background: transparent;
      margin: 10px 0;
    }
    input[type=range]:focus {
      outline: none;
    }
    input[type=range]::-webkit-slider-runnable-track {
      width: 100%;
      height: 8px;
      cursor: pointer;
      background: #334155;
      border-radius: 4px;
    }
    input[type=range]::-webkit-slider-thumb {
      height: 24px;
      width: 24px;
      border-radius: 50%;
      background: #38bdf8;
      cursor: pointer;
      -webkit-appearance: none;
      margin-top: -8px;
      box-shadow: 0 2px 5px rgba(0,0,0,0.3);
      transition: transform 0.1s;
    }
    input[type=range]::-webkit-slider-thumb:active {
      transform: scale(1.1);
    }
    .connecting-placeholder {
      position: absolute;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      color: #94a3b8;
      font-size: 1rem;
    }
  </style>
</head>
<body>
  <div class="wrapper">
    <h1>Camera View</h1>
    <div class="card">
      <div class="video-container">
        <div class="connecting-placeholder">Loading stream...</div>
        <img src="" id="stream" onerror="this.style.display='none'" onload="this.style.display='block'; document.querySelector('.connecting-placeholder').style.display='none'" alt="Camera Stream">
      </div>
      <div class="controls">
        <div class="slider-label">
          <span>Servo Pos</span>
          <span class="value-badge"><span id="servoValue">0</span>°</span>
        </div>
        <input type="range" id="servoSlider" min="0" max="180" value="0" oninput="updateServo(this.value)">
      </div>
    </div>
  </div>
  <script>
    document.getElementById('stream').src = window.location.protocol + "//" + window.location.hostname + ":81/stream";

    let sendTimeout = null;
    let currentController = null;
    function updateServo(val) {
      document.getElementById('servoValue').innerText = val;
      
      if (sendTimeout) clearTimeout(sendTimeout);
      
      sendTimeout = setTimeout(() => {
        // Abort the previous request if it's still hanging
        if (currentController) {
          currentController.abort();
        }
        currentController = new AbortController();
        
        fetch(`/servo?angle=${val}`, { 
          signal: currentController.signal,
          keepalive: false // Ensure connection is closed after fetching
        }).catch(e => {
          if (e.name !== 'AbortError') console.error(e);
        });
      }, 100); // Increased debounce to 100ms
    }
  </script>
</body>
</html>
)rawliteral";
