#!/usr/bin/php-cgi
<?php
header("Content-Type: text/html");
echo "<html><body>";
echo "<h1>PHP CGI Test</h1>";
echo "<p>PHP Version: " . phpversion() . "</p>";
echo "<p>Method: " . ($_SERVER['REQUEST_METHOD'] ?? 'NONE') . "</p>";
echo "<p>Query: " . ($_SERVER['QUERY_STRING'] ?? 'NONE') . "</p>";
echo "</body></html>";
?>
