<?php
/**
 * Database connection template.
 * Copy this file to `connection.php` on your server and fill in your MySQL credentials.
 * NEVER commit `connection.php` to Git (ignored via .gitignore).
 */

$servername = "localhost";
$username   = "YOUR_DB_USERNAME";
$password   = "YOUR_DB_PASSWORD";
$dbname     = "YOUR_DB_NAME";

$conn = mysqli_connect($servername, $username, $password, $dbname);

if (!$conn) {
    die("Connection failed: " . mysqli_connect_error());
}
?>
