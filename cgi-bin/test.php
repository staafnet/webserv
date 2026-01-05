#!/usr/bin/php-cgi
<?php
header("Content-Type: text/html");
?>
<!DOCTYPE html>
<html>
<head>
	<title>CGI Test - PHP</title>
</head>
<body>
	<h1>CGI Script Works!</h1>
	<h2>PHP Info:</h2>
	<p><strong>PHP Version:</strong> <?php echo phpversion(); ?></p>
	
	<h2>Server Variables:</h2>
	<ul>
	<?php
	foreach ($_SERVER as $key => $value) {
		echo "<li><strong>$key</strong>: $value</li>";
	}
	?>
	</ul>
</body>
</html>
