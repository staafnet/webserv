#!/bin/bash

echo "Content-Type: text/html"
echo ""

METHOD="${REQUEST_METHOD:-NONE}"
QUERY="${QUERY_STRING:-NONE}"

echo "<html><body>"
echo "<h1>Bash CGI Test</h1>"
echo "<p>Method: $METHOD</p>"
echo "<p>Query: $QUERY</p>"
echo "<p>Date: $(date)</p>"
echo "</body></html>"
