#!/usr/bin/python3
import os
import sys

print("Content-Type: text/html\r")
print("\r")
print("<html>")
print("<head><title>CGI Test - Python</title></head>")
print("<body>")
print("<h1>CGI Script Works!</h1>")
print("<h2>Environment Variables:</h2>")
print("<ul>")

for key, value in sorted(os.environ.items()):
	print(f"<li><strong>{key}</strong>: {value}</li>")

print("</ul>")
print("</body>")
print("</html>")
