<?php
include "connection.php";

$value1 = $_POST['value1'];
$value2 = $_POST['value2'];
$value3 = $_POST['value3'];
$value4 = $_POST['value4'];
$value5 = $_POST['value5'];
$value6 = $_POST['value6'];
$value7 = $_POST['value7'];
$value8 = $_POST['value8'];
$value9 = $_POST['value9'];


date_default_timezone_set('Asia/Kolkata');
$time = date("Y-m-d H:i:s");  // Fixed format

// Rename your table to something like 'data_4812' instead of just '4812'
$sql = "INSERT INTO `4930` (value1, value2,value3, value4,value5, value6, value7, value8, value9,  reading_time) VALUES ('$value1', '$value2','$value3', '$value4','$value5', '$value6','$value7', '$value8','$value9','$time')";
$result = mysqli_query($conn, $sql);

if($result) {
    echo "Values Fetched Successfully";
} else {
    echo "Values Failed to Fetch: " . mysqli_error($conn);  // Added error reporting
}

$var1 = "SELECT * FROM `4930`";
$var2 = mysqli_query($conn, $var1);

if(mysqli_num_rows($var2) > 50) {
    $del = "DELETE FROM `4930` ORDER BY id LIMIT 1";
    $var3 = mysqli_query($conn, $del);
    if($var3) {
        echo " Deleted";
    }
}
?>