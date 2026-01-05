#!/usr/bin/python3
import os

print("Content-Type: text/html\r")
print("\r")
print("<html><body>")
print("<h1>Python CGI Test</h1>")
print("<p>Method: " + os.environ.get('REQUEST_METHOD', 'NONE') + "</p>")
print("<p>Query: " + os.environ.get('QUERY_STRING', 'NONE') + "</p>")
print("</body></html>")
