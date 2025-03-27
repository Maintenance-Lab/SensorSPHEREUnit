#pragma once
#include <Arduino.h>

//We store this in Program Memory (Flash memory) to save RAM
//This is the HTML code for the Wi-Fi configuration page
static const char g_indexHtml[] PROGMEM = R"rawliteral(
    <!DOCTYPE HTML>
    <html lang="en">
    <head>
        <meta charset="UTF-8">
        <meta name="viewport" content="width=device-width, initial-scale=1.0">
        <title>SensorSPHERE Network Setup</title>
        <style>
            body {
                font-family: Arial, sans-serif;
                background-color: #f0f4f8;
                color: #333;
                margin: 0;
                padding: 0;
                display: flex;
                justify-content: center;
                align-items: center;
                height: 100vh;
            }
    
            .container {
                background-color: #ffffff;
                padding: 2em;
                border-radius: 10px;
                box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1);
                max-width: 400px;
                width: 100%;
                text-align: center;
            }
    
            h2 {
                color: #009688;
                margin-bottom: 1em;
            }
    
            input[type="text"], input[type="password"] {
                width: 100%;
                padding: 0.75em;
                margin-bottom: 1em;
                border: 1px solid #ddd;
                border-radius: 5px;
                font-size: 16px;
            }
    
            input[type="submit"] {
                background-color: #009688;
                color: white;
                border: none;
                padding: 0.75em 1.5em;
                border-radius: 5px;
                font-size: 16px;
                cursor: pointer;
                transition: background-color 0.3s ease;
            }
    
            input[type="submit"]:hover {
                background-color: #00796b;
            }
    
            p {
                font-size: 14px;
                color: #666;
            }
    
            .status {
                margin-top: 1em;
                font-size: 16px;
                color: #009688;
            }
    
            .status.error {
                color: #e53935;
            }
        </style>
        <script>
            function submitForm(event) {
                event.preventDefault(); // Prevent page from refreshing
                const ssid = document.getElementById('ssid').value;
                const password = document.getElementById('password').value;
    
                const xhr = new XMLHttpRequest();
                xhr.open("GET", `/get?ssid=${ssid}&password=${password}`, true);
                xhr.timeout = 10000;
                xhr.onreadystatechange = function () {
                    if (xhr.readyState == 4) {
                        if (xhr.status == 200 && xhr.responseText === "success") {
                            // Success feedback
                            document.getElementById('status').innerHTML = 'Successfully connected to the network!';
                            document.getElementById('status').classList.remove('error');
                            document.getElementById('status').classList.add('success');
                        } else if (xhr.status == 500){
                            // Failure feedback
                            document.getElementById('status').innerHTML = 'Connection failed. Please try again.';
                            document.getElementById('status').classList.remove('success');
                            document.getElementById('status').classList.add('error');
                        }
                    }
                };
    
                xhr.ontimeout = function () {
                document.getElementById('status').innerHTML = 'Request timed out. Are you still connected to the network?';
                document.getElementById('status').classList.remove('success');
                document.getElementById('status').classList.add('error');
                };
    
                xhr.send();
                document.getElementById('status').innerHTML = 'Attempting to connect... Please wait.';
                document.getElementById('status').classList.remove('success', 'error');
            }
        </script>
    </head>
    <body>
        <div class="container">
            <h2>SensorSPHERE Wi-Fi Setup</h2>
            <p>Enter your network credentials below to connect SensorSPHERE to your Wi-Fi.</p>
            <form id="wifiForm" onsubmit="submitForm(event)">
                <input type="text" id="ssid" name="ssid" placeholder="Wi-Fi SSID" required>
                <input type="password" id="password" name="password" placeholder="Wi-Fi Password" required>
                <input type="submit" value="Connect">
            </form>
            <p id="status" class="status"></p>
        </div>
    </body>
    </html>
    )rawliteral";