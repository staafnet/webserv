#!/usr/bin/env python3
import os
import sys
import http.cookies

# Get session from cookie
cookie = http.cookies.SimpleCookie()
if 'HTTP_COOKIE' in os.environ:
    cookie.load(os.environ['HTTP_COOKIE'])

session_id = None
visit_count = 1

if 'sessionid' in cookie:
    session_id = cookie['sessionid'].value
    # In real implementation, lookup session in server storage
    # For demo, we'll just increment based on cookie presence
    visit_count = 1
else:
    # Create new session ID (simple demo)
    import time
    session_id = f"sess_{int(time.time())}"

# Increment visit counter (in production, this would be server-side)
# For CGI demo, we simulate with query string or just show concept
if 'QUERY_STRING' in os.environ:
    query = os.environ['QUERY_STRING']
    if 'count=' in query:
        try:
            visit_count = int(query.split('count=')[1].split('&')[0])
        except:
            pass

# HTTP Response
print("Content-Type: text/html\r")
print(f"Set-Cookie: sessionid={session_id}; Path=/; Max-Age=3600\r")
print(f"Set-Cookie: visit_count={visit_count}; Path=/; Max-Age=3600\r")
print("\r")

# HTML Page
print("""<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Python Session CGI Demo</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            max-width: 800px;
            margin: 50px auto;
            padding: 20px;
            background: #f5f5f5;
        }
        .container {
            background: white;
            padding: 40px;
            border-radius: 10px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        h1 {
            color: #333;
            border-bottom: 3px solid #2196F3;
            padding-bottom: 10px;
        }
        .session-info {
            background: #e3f2fd;
            padding: 20px;
            border-radius: 5px;
            margin: 20px 0;
        }
        .counter {
            font-size: 36px;
            color: #2196F3;
            text-align: center;
            margin: 20px 0;
        }
        button {
            background: #2196F3;
            color: white;
            border: none;
            padding: 15px 30px;
            font-size: 16px;
            border-radius: 5px;
            cursor: pointer;
            margin: 10px;
        }
        button:hover {
            background: #1976D2;
        }
        code {
            background: #f5f5f5;
            padding: 2px 6px;
            border-radius: 3px;
            font-family: monospace;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🐍 Python Session CGI Demo</h1>
        <p>This CGI script demonstrates cookie and session management using Python.</p>
        
        <div class="session-info">
            <h3>Session Information:</h3>
            <p><strong>Session ID:</strong> <code>""" + session_id + """</code></p>
            <p><strong>Visit Count:</strong> <span class="counter">""" + str(visit_count) + """</span></p>
        </div>
        
        <div style="text-align: center;">
            <button onclick="location.reload()">Refresh Page</button>
            <button onclick="window.location.href='/'">Back to Home</button>
        </div>
        
        <div style="margin-top: 30px; font-size: 14px; color: #666;">
            <h3>Technical Details:</h3>
            <ul>
                <li><strong>CGI Script:</strong> Python 3</li>
                <li><strong>Cookie Headers:</strong> Set-Cookie with sessionid and visit_count</li>
                <li><strong>Max-Age:</strong> 3600 seconds (1 hour)</li>
                <li><strong>Path:</strong> / (available site-wide)</li>
            </ul>
        </div>
    </div>
</body>
</html>
""")
