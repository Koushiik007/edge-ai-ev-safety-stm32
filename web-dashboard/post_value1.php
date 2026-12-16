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
$value10 = $_POST['value10'];
$value11 = $_POST['value11'];
$value12 = $_POST['value12'];
$value13= $_POST['value13'];
$value14 = $_POST['value14'];
$value15= $_POST['value15'];
$value16= $_POST['value16'];
$value17= $_POST['value17'];
$value18= $_POST['value18'];


date_default_timezone_set('Asia/Kolkata');
$time = date("Y-m-d H:i:s");  // Fixed format

// Rename your table to something like 'data_4812' instead of just '4812'
$sql = "INSERT INTO `4930_1` (value1, value2,value3, value4,value5, value6, value7, value8, value9,value10, value11,value12, value13,value14, value15, value16, value17, value18,  reading_time) VALUES ('$value1', '$value2','$value3', '$value4','$value5', '$value6','$value7', '$value8','$value9','$value10', '$value11','$value12', '$value13','$value14', '$value15','$value16', '$value17','$value18','$time')";
$result = mysqli_query($conn, $sql);

if($result) {
    echo "Values Fetched Successfully";
} else {
    echo "Values Failed to Fetch: " . mysqli_error($conn);  // Added error reporting
}

$var1 = "SELECT * FROM `4930_1`";
$var2 = mysqli_query($conn, $var1);

if(mysqli_num_rows($var2) > 50) {
    $del = "DELETE FROM `4930_1` ORDER BY id LIMIT 1";
    $var3 = mysqli_query($conn, $del);
    if($var3) {
        echo " Deleted";
    }
}
?>