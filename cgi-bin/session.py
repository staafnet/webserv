#!/usr/bin/env python3
import os
import time
import http.cookies

cookie = http.cookies.SimpleCookie()
if 'HTTP_COOKIE' in os.environ:
    cookie.load(os.environ['HTTP_COOKIE'])

if 'sessionid' in cookie:
    session_id = cookie['sessionid'].value
else:
    session_id = f"sess_{int(time.time())}"

print("Content-Type: text/html\r")
print(f"Set-Cookie: sessionid={session_id}; Path=/\r")
print("\r")

print("<html><body>")
print("<h1>Python Session Test</h1>")
print(f"<p>Session ID: {session_id}</p>")
print("<p>Refresh to keep same session</p>")
print("</body></html>")
