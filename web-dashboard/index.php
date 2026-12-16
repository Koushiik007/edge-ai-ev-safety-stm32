<?php
include("connection.php");

// =====================================================
// LEFT SIDE VALUES: From `4930` table (latest row)
// =====================================================
$sql = "SELECT * FROM `4930` ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $sql);
$row = mysqli_fetch_assoc($result);

$value1 = $row["value1"] ?? 0;
$value2 = $row["value2"] ?? 0;
$value3 = $row["value3"] ?? 0;
$value4 = $row["value4"] ?? 0;
$value5 = $row["value5"] ?? 0;
$value6 = $row["value6"] ?? 0;
$value7 = $row["value7"] ?? 0;
$value8 = $row["value8"] ?? 0;
$value9 = $row["value9"] ?? 0;
$reading_time = $row["reading_time"] ?? date('Y-m-d H:i:s');

// Motor fault display logic
if ($value6 == 0) $motorFaultDisplay = "No Motor Fault";
elseif ($value6 == 1) $motorFaultDisplay = "Bearing Damage";
elseif ($value6 == 2) $motorFaultDisplay = "Unbalanced Load";
elseif ($value6 == 3) $motorFaultDisplay = "Overload / Over Current Fault";
else $motorFaultDisplay = "Unknown Fault";

$toxicGasDisplay = ($value7 == 0) ? "No Toxic gas Detected" : "Toxic gas Detected";
$highTempDisplay = ($value8 == 0) ? "Normal Temperature" : "High Temperature";

// Write JSON
$data = [
    "Value1" => $value1, "Value2" => $value2, "Value3" => $value3,
    "Value4" => $value4, "Value5" => $value5,
    "Value6" => $motorFaultDisplay,
    "Value7" => $toxicGasDisplay,
    "Value8" => $highTempDisplay,
    "Value9" => $value9,
    "reading_time" => $reading_time
];
file_put_contents("light.json", json_encode($data, JSON_PRETTY_PRINT));

// =====================================================
// RIGHT SIDE REASONS: From `4930_1` table (latest row)
// value1 = Temperature reason
// value2 = Pressure reason
// value3 = Humidity reason
// value4 = Current reason
// value5 = Gas reason
// value6 = Motor Fault reason
// value7 = Toxic Gas reason
// value8 = High Temp reason
// value9 = Vibration reason
// reading_time = Time reason
// =====================================================
$reasonSql = "SELECT * FROM `4930_1` ORDER BY id DESC LIMIT 1";
$reasonResult = mysqli_query($conn, $reasonSql);
$reasonRow = mysqli_fetch_assoc($reasonResult);

$r1 = $reasonRow["value10"] ?? "No predictive reason available.";
$r2 = $reasonRow["value11"] ?? "No predictive reason available.";
$r3 = $reasonRow["value12"] ?? "No predictive reason available.";
$r4 = $reasonRow["value13"] ?? "No predictive reason available.";
$r5 = $reasonRow["value14"] ?? "No predictive reason available.";
$r6 = $reasonRow["value15"] ?? "No predictive reason available.";
$r7 = $reasonRow["value16"] ?? "No predictive reason available.";
$r8 = $reasonRow["value17"] ?? "No predictive reason available.";
$r9 = $reasonRow["value18"] ?? "No predictive reason available.";
$r10 = $reasonRow["reading_time"] ?? "No predictive reason available.";

// Analysis மற்றும் Suggestion-ஐ பிரிக்கும் Function
function splitReason($text) {
    // "Suggestion:" என்ற வார்த்தையைக் கண்டறிந்து அதை பிரிக்கிறது
    $parts = preg_split('/Suggestion:/i', $text);
    
    $analysis = isset($parts[0]) ? trim(str_replace('Analysis:', '', $parts[0])) : '';
    $suggestion = isset($parts[1]) ? trim($parts[1]) : '';
    
    return [
        'analysis' => $analysis,
        'suggestion' => $suggestion
    ];
}

// ஒவ்வொரு reason-ஐயும் பிரிக்கவும்
$r1_parts = splitReason($r1);
$r2_parts = splitReason($r2);
$r3_parts = splitReason($r3);
$r4_parts = splitReason($r4);
$r5_parts = splitReason($r5);
$r6_parts = splitReason($r6);
$r7_parts = splitReason($r7);
$r8_parts = splitReason($r8);
$r9_parts = splitReason($r9);
$r10_parts = splitReason($r10);
?>
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0"/>
  <title>⚡ EV Edge AI · Predictive Maintenance</title>
  <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css" rel="stylesheet">
  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.7.2/css/all.min.css">
  <link href="https://fonts.googleapis.com/css2?family=Space+Grotesk:wght@300;400;500;600;700;800&display=swap" rel="stylesheet">
  <style>
    * { margin: 0; padding: 0; box-sizing: border-box; }
    body {
      font-family: 'Space Grotesk', sans-serif;
      background: #0c0f1e;
      background-image: radial-gradient(circle at 20% 30%, #171f3a 0%, #080b16 100%);
      min-height: 100vh;
      color: #eaf0f6;
    }
    .glass-nav {
      background: rgba(10, 14, 30, 0.8);
      backdrop-filter: blur(14px);
      border-bottom: 1px solid rgba(0, 255, 200, 0.15);
      padding: 0.9rem 2.5rem;
      position: sticky; top: 0; z-index: 1000;
    }
    .nav-brand {
      display: flex; align-items: center; gap: 14px;
      font-weight: 700; font-size: 1.5rem; color: #f0faff;
    }
    .nav-brand i {
      background: linear-gradient(145deg, #00f0b0, #0090ff);
      -webkit-background-clip: text; -webkit-text-fill-color: transparent;
      font-size: 2rem;
    }
    .nav-brand span {
      background: linear-gradient(145deg, #e0f2fe, #b6e6ff);
      -webkit-background-clip: text; -webkit-text-fill-color: transparent;
    }
    .btn-glass {
      background: rgba(0, 255, 200, 0.06);
      border: 1px solid rgba(0, 255, 200, 0.25);
      padding: 8px 24px; border-radius: 60px;
      color: #c8f0e8; text-decoration: none; font-weight: 600;
      display: inline-flex; align-items: center; gap: 10px;
    }
    .btn-glass:hover { background: rgba(0, 255, 200, 0.15); color: #fff; }
    .main-container { max-width: 1440px; margin: 0 auto; padding: 2rem; }
    .hero-title {
      font-size: 2.6rem; font-weight: 700;
      background: linear-gradient(135deg, #e0f2fe 0%, #89d4ff 50%, #00f0b0 100%);
      -webkit-background-clip: text; -webkit-text-fill-color: transparent;
      text-align: center;
    }
    .hero-sub { color: #9bb8d4; text-align: center; margin-bottom: 2rem; }

    /* ===== ROW: LEFT SENSOR CARD + RIGHT REASON CARD ===== */
    .sensor-row {
      display: grid;
      grid-template-columns: minmax(240px, 320px) 1fr;
      gap: 1.8rem;
      margin-bottom: 1.8rem;
      align-items: stretch;
    }

    /* LEFT SENSOR CARD */
    .sensor-card {
      border-radius: 32px;
      padding: 1.8rem 1.2rem;
      display: flex; flex-direction: column;
      align-items: center; justify-content: center;
      text-align: center; min-height: 180px;
      background: rgba(18, 26, 45, 0.7);
      border: 1px solid rgba(0, 255, 200, 0.08);
      box-shadow: 0 12px 35px -8px rgba(0, 0, 0, 0.7);
      transition: 0.25s ease;
    }
    .sensor-card:hover { transform: translateY(-4px); }
    .card-temp { background: linear-gradient(145deg, #0d1f2b, #142b38); border-left: 3px solid #00b4d8; }
    .card-air  { background: linear-gradient(145deg, #1b122b, #2a1b3d); border-left: 3px solid #b48aff; }
    .card-soil { background: linear-gradient(145deg, #0f261f, #15352a); border-left: 3px solid #20d6a0; }
    .card-rain { background: linear-gradient(145deg, #0f2538, #143349); border-left: 3px solid #4fc3ff; }
    .card-dam  { background: linear-gradient(145deg, #2b1414, #3d1f1f); border-left: 3px solid #ff6670; }
    .card-wind { background: linear-gradient(145deg, #181b2e, #232a42); border-left: 3px solid #7b8cff; }
    .card-time { background: linear-gradient(145deg, #1f1b12, #2f281a); border-left: 3px solid #f9a95c; }

    .card-icon {
      width: 60px; height: 60px; border-radius: 20px;
      display: flex; align-items: center; justify-content: center;
      margin-bottom: 0.8rem;
      background: rgba(255,255,255,0.04);
    }
    .card-icon i { font-size: 1.8rem; color: #d4edff; }
    .card-label {
      font-size: 0.9rem; text-transform: uppercase;
      letter-spacing: 1.8px; font-weight: 600;
      color: #aac3db; margin-bottom: 0.2rem;
    }
    .card-value {
      font-size: 1.6rem; font-weight: 600;
      background: linear-gradient(145deg, #f0faff, #b6d6f0);
      -webkit-background-clip: text; -webkit-text-fill-color: transparent;
    }
    .badge-status {
      background: rgba(0, 255, 200, 0.08);
      border: 1px solid rgba(0, 255, 200, 0.15);
      padding: 2px 14px; border-radius: 50px;
      font-size: 0.7rem; color: #8acfcf; margin-top: 6px;
    }

    /* RIGHT REASON CARD (long straight) */
    .reason-card {
      border-radius: 28px;
      padding: 1.5rem 2rem 1.5rem 2rem; /* top right bottom left */
      background: rgba(16, 22, 40, 0.75);
      border: 1px solid rgba(0, 255, 200, 0.12);
      box-shadow: 0 8px 24px -6px rgba(0, 0, 0, 0.7);
      display: flex; 
      flex-direction: column;
      justify-content: flex-start;   /* content starts from top */
      position: relative;
      overflow: hidden;
    }
    .reason-card::after {
      content: '';
      position: absolute; top: 0; left: 0;
      width: 4px; height: 100%;
      background: linear-gradient(180deg, #00f0b0, #0090ff);
      opacity: 0.6;
    }

    /* ===== AI PREDICTION HEADER — TOP CENTER ===== */
    .reason-header {
      display: flex;
      align-items: center;
      justify-content: center;   /* horizontally centered */
      gap: 10px;
      width: 100%;
      margin-top: 0;             /* stick to top */
      margin-bottom: 0.75rem;    /* space before reason text */
      padding-bottom: 0.4rem;
    }
    .reason-header i {
      font-size: 1.4rem;
      color: #00f0b0;
    }
    .reason-header h3 {
      font-size: 1.05rem;
      font-weight: 600;
      color: #b6e6ff;
      margin: 0;
      text-align: center;
      letter-spacing: 0.3px;
    }

    .reason-text {
  font-size: 1.35rem; /* Font size அதிகரிக்கப்பட்டது */
  color: #d0e4f5; 
  line-height: 1.7;   /* வரிகளுக்கு இடையே சிறிது இடைவெளி */
  padding-left: 1rem;
  border-left: 2px solid rgba(0, 240, 176, 0.3);
}

/* Analysis மற்றும் Suggestion-க்கு தனி ஸ்டைல் */
.reason-text .analysis-line,
.reason-text .suggestion-line {
  display: block;      /* இது ஒவ்வொன்றையும் புதிய வரியில் கொண்டு வரும் */
  margin-bottom: 0.8rem; /* வரிகளுக்கு இடையே இடைவெளி */
}

.reason-text .analysis-line strong,
.reason-text .suggestion-line strong {
  color: #00f0b0;      /* heading-க்கு பிரகாசமான நிறம் */
  font-weight: 700;
}

    @media (max-width: 900px) {
      .sensor-row { grid-template-columns: 1fr; }
      .hero-title { font-size: 1.8rem; }
    }
  </style>
</head>
<body>

<nav class="glass-nav">
  <div class="d-flex justify-content-between align-items-center flex-wrap gap-3">
    <div class="nav-brand">
      <i class="fas fa-bolt"></i>
      <span>EV·EDGE AI</span>
    </div>
    <a href="history.php" class="btn-glass"><i class="fas fa-chart-line"></i> History</a>
  </div>
</nav>

<div class="main-container">
  <h1 class="hero-title">⚡ AI–driven safety & predictive maintenance</h1>
  <div class="hero-sub"><i class="fas fa-microchip"></i> edge intelligence · EV industry · realtime</div>

  <!-- 1. TEMPERATURE -->
  <div class="sensor-row">
    <div class="sensor-card card-temp">
      <div class="card-icon"><i class="fas fa-thermometer-half"></i></div>
      <div class="card-label">Temperature</div>
      <div class="card-value"><?= htmlspecialchars($value1) ?></div>
      <div class="badge-status">°C</div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r1_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r1_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 2. PRESSURE -->
  <div class="sensor-row">
    <div class="sensor-card card-air">
      <div class="card-icon"><i class="fas fa-gauge-high"></i></div>
      <div class="card-label">Barometric Pressure</div>
      <div class="card-value"><?= htmlspecialchars($value2) ?></div>
      <div class="badge-status">hPa</div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r2_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r2_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 3. HUMIDITY -->
  <div class="sensor-row">
    <div class="sensor-card card-soil">
      <div class="card-icon"><i class="fas fa-droplet"></i></div>
      <div class="card-label">Humidity</div>
      <div class="card-value"><?= htmlspecialchars($value3) ?></div>
      <div class="badge-status">%</div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r3_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r3_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 4. CURRENT -->
  <div class="sensor-row">
    <div class="sensor-card card-rain">
      <div class="card-icon"><i class="fas fa-bolt"></i></div>
      <div class="card-label">Current</div>
      <div class="card-value"><?= htmlspecialchars($value4) ?></div>
      <div class="badge-status">A</div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r4_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r4_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 5. GAS -->
  <div class="sensor-row">
    <div class="sensor-card card-wind">
      <div class="card-icon"><i class="fas fa-industry"></i></div>
      <div class="card-label">Gas Sensor</div>
      <div class="card-value"><?= htmlspecialchars($value5) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r5_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r5_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 6. MOTOR FAULT -->
  <div class="sensor-row">
    <div class="sensor-card card-dam">
      <div class="card-icon"><i class="fas fa-car"></i></div>
      <div class="card-label">Motor Fault</div>
      <div class="card-value"><?= htmlspecialchars($motorFaultDisplay) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r6_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r6_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 7. TOXIC GAS -->
  <div class="sensor-row">
    <div class="sensor-card card-air" style="border-left-color:#ff7b9c;">
      <div class="card-icon"><i class="fas fa-skull-crossbones"></i></div>
      <div class="card-label">Toxic Gas</div>
      <div class="card-value"><?= htmlspecialchars($toxicGasDisplay) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r7_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r7_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 8. HIGH TEMP -->
  <div class="sensor-row">
    <div class="sensor-card card-temp" style="border-left-color:#ff6b4a;">
      <div class="card-icon"><i class="fas fa-fire"></i></div>
      <div class="card-label">High Temp</div>
      <div class="card-value"><?= htmlspecialchars($highTempDisplay) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r8_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r8_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 9. VIBRATION -->
  <div class="sensor-row">
    <div class="sensor-card card-wind">
      <div class="card-icon"><i class="fas fa-wave-square"></i></div>
      <div class="card-label">Vibration</div>
      <div class="card-value"><?= htmlspecialchars($value9) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-brain"></i><h3>AI Prediction</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Analysis:</strong> <?= htmlspecialchars($r9_parts['analysis']) ?>
    </div>
    <div class="suggestion-line">
        <strong>Suggestion:</strong> <?= htmlspecialchars($r9_parts['suggestion']) ?>
    </div>
</div>    </div>
  </div>

  <!-- 10. LAST READING -->
  <div class="sensor-row">
    <div class="sensor-card card-time">
      <div class="card-icon"><i class="fas fa-clock"></i></div>
      <div class="card-label">Last Reading</div>
      <div class="card-value"><?= htmlspecialchars($reading_time) ?></div>
    </div>
    <div class="reason-card">
      <div class="reason-header"><i class="fas fa-clock"></i><h3>Reading Time</h3></div>
<div class="reason-text">
    <div class="analysis-line">
        <strong>Last Reading :</strong> <?= htmlspecialchars($r10_parts['analysis']) ?>
    </div>
    
</div>    </div>
  </div>

</div>

<script src="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/js/bootstrap.bundle.min.js"></script>
</body>
</html>