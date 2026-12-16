<?php
include("connection.php");

// Fetch all rows from database
$sql = "SELECT * FROM `4930` ORDER BY id DESC";
$result = mysqli_query($conn, $sql);

// Conditional display logic for value6 (Motor Fault)
function getStatusDisplay($value) {
    if ($value == 0) return "No Motor Fault";
    elseif ($value == 1) return "Bearing Damage";
    elseif ($value == 2) return "Unbalanced Load";
    elseif ($value == 3) return "Overload / Over Current Fault";
    else return "Unknown Fault";
}

function getToxicDisplay($value) {
    if ($value == 0) return "No Toxic gas Detected";
    else if ($value == 1) return "Toxic gas Detected";
    else return "--";
}

function getTempDisplay($value) {
    if ($value == 0) return "Normal Temperature";
    else if ($value == 1) return "High Temperature";
    else return "--";
}
?>

<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0"/>
  <title>⚡ EV Edge AI · History</title>
  <!-- Bootstrap + Icons + Fonts -->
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

    /* ----- GLASS NAVIGATION (cyber/EV flavour) ----- */
    .glass-nav {
      background: rgba(10, 14, 30, 0.8);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      border-bottom: 1px solid rgba(0, 255, 200, 0.15);
      box-shadow: 0 8px 32px rgba(0, 0, 0, 0.6);
      padding: 0.9rem 2.5rem;
      position: sticky;
      top: 0;
      z-index: 1000;
    }

    .nav-brand {
      display: flex;
      align-items: center;
      gap: 14px;
      font-weight: 700;
      font-size: 1.5rem;
      color: #f0faff;
      letter-spacing: -0.3px;
    }

    .nav-brand i {
      background: linear-gradient(145deg, #00f0b0, #0090ff);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
      font-size: 2rem;
      filter: drop-shadow(0 0 10px rgba(0, 240, 180, 0.4));
    }

    .nav-brand span {
      background: linear-gradient(145deg, #e0f2fe, #b6e6ff);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
    }

    .btn-glass {
      background: rgba(0, 255, 200, 0.06);
      backdrop-filter: blur(6px);
      border: 1px solid rgba(0, 255, 200, 0.25);
      padding: 8px 24px;
      border-radius: 60px;
      color: #c8f0e8;
      text-decoration: none;
      font-weight: 600;
      font-size: 0.95rem;
      transition: all 0.25s ease;
      display: inline-flex;
      align-items: center;
      gap: 10px;
      letter-spacing: 0.3px;
    }

    .btn-glass i { color: #00f0b0; }

    .btn-glass:hover {
      background: rgba(0, 255, 200, 0.15);
      border-color: #00f0b0;
      color: #ffffff;
      box-shadow: 0 0 20px rgba(0, 240, 176, 0.2);
      transform: translateY(-2px);
    }

    /* ----- MAIN CONTAINER ----- */
    .main-container {
      max-width: 1440px;
      margin: 0 auto;
      padding: 2rem 2rem 1.5rem;
      position: relative;
      z-index: 2;
    }

    /* hero */
    .hero-section {
      text-align: center;
      margin-bottom: 2.8rem;
    }

    .hero-title {
      font-size: 2.6rem;
      font-weight: 700;
      letter-spacing: -0.5px;
      background: linear-gradient(135deg, #e0f2fe 0%, #89d4ff 50%, #00f0b0 100%);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
      text-shadow: 0 0 40px rgba(0, 240, 176, 0.15);
    }

    .hero-sub {
      color: #9bb8d4;
      font-weight: 300;
      letter-spacing: 1px;
      border-top: 1px solid rgba(0, 255, 200, 0.1);
      display: inline-block;
      padding-top: 0.6rem;
      margin-top: 0.2rem;
    }

    /* ----- TABLE CONTAINER (matches index card style) ----- */
    .table-container {
      background: rgba(18, 26, 45, 0.7);
      backdrop-filter: blur(4px);
      border-radius: 32px;
      border: 1px solid rgba(0, 255, 200, 0.08);
      box-shadow: 0 12px 35px -8px rgba(0, 0, 0, 0.7);
      overflow: hidden;
      position: relative;
      margin-bottom: 1.5rem;
    }

    .table-container::before {
      content: '';
      position: absolute;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      border-radius: 32px;
      padding: 2px;
      background: linear-gradient(145deg, rgba(0, 240, 176, 0.15), rgba(0, 144, 255, 0.10));
      -webkit-mask: linear-gradient(#fff 0 0) content-box, linear-gradient(#fff 0 0);
      -webkit-mask-composite: xor;
      mask-composite: exclude;
      pointer-events: none;
    }

    .data-table {
      width: 100%;
      border-collapse: collapse;
      position: relative;
      z-index: 1;
    }

    .data-table thead {
      background: rgba(0, 240, 176, 0.05);
      border-bottom: 2px solid rgba(0, 255, 200, 0.15);
    }

    .data-table th {
      padding: 1.25rem 1.5rem;
      text-align: left;
      font-size: 0.75rem;
      font-weight: 700;
      text-transform: uppercase;
      letter-spacing: 1.5px;
      color: #aac3db;
      white-space: nowrap;
    }

    .data-table td {
      padding: 1.1rem 1.5rem;
      font-size: 0.9rem;
      font-weight: 500;
      border-bottom: 1px solid rgba(255, 255, 255, 0.03);
      color: #eaf0f6;
      vertical-align: middle;
    }

    .data-table tbody tr {
      transition: background 0.2s ease;
    }

    .data-table tbody tr:hover {
      background: rgba(0, 255, 200, 0.04);
    }

    .data-table tbody tr:last-child td {
      border-bottom: none;
    }

    /* Value styling - matches index cards */
    .value-display {
      font-weight: 600;
      background: linear-gradient(145deg, #f0faff, #b6d6f0);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
    }

    /* Unit styling - matches index page */
    .unit-display {
      font-weight: 500;
      color: #8ab3d0;
      font-size: 0.75rem;
      margin-left: 2px;
    }

    /* Status display - same style as other values */
    .status-display {
      font-weight: 600;
      background: linear-gradient(145deg, #f0faff, #b6d6f0);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
    }

    /* ID column */
    .id-column {
      font-weight: 800;
      color: rgba(255, 255, 255, 0.2);
      font-size: 0.8rem;
    }

    /* Time column */
    .time-column {
      font-family: 'Space Grotesk', monospace;
      font-size: 0.8rem;
      color: #8ab3d0;
      letter-spacing: 0.3px;
      white-space: nowrap;
    }

    /* Empty dataset */
    .no-data {
      text-align: center;
      padding: 5rem 2rem;
      color: #5b7390;
    }

    .no-data i {
      font-size: 3.5rem;
      margin-bottom: 1.25rem;
      color: rgba(0, 240, 176, 0.2);
    }

    .no-data p {
      font-size: 1.1rem;
      font-weight: 400;
    }

    /* Table scroll */
    .table-responsive {
      padding: 0.5rem;
    }

    .table-responsive::-webkit-scrollbar {
      height: 6px;
    }
    .table-responsive::-webkit-scrollbar-track {
      background: rgba(255, 255, 255, 0.02);
      border-radius: 10px;
    }
    .table-responsive::-webkit-scrollbar-thumb {
      background: #2f4160;
      border-radius: 10px;
    }
    .table-responsive::-webkit-scrollbar-thumb:hover {
      background: #00f0b0;
    }

    /* footer */
    .copyright {
      text-align: center;
      margin-top: 2.5rem;
      padding-top: 1.2rem;
      border-top: 1px solid rgba(0, 255, 200, 0.05);
      color: #5b7390;
      font-size: 0.8rem;
      letter-spacing: 1px;
      display: flex;
      justify-content: center;
      align-items: center;
      gap: 12px;
    }

    .copyright i {
      color: #00f0b0;
      font-size: 0.9rem;
    }

    /* responsive */
    @media (max-width: 768px) {
      .main-container { padding: 1rem; }
      .hero-title { font-size: 1.8rem; }
      .glass-nav { padding: 0.8rem 1.2rem; }
      .nav-brand { font-size: 1.1rem; }
      .data-table th, .data-table td {
        padding: 0.8rem 0.9rem;
        font-size: 0.75rem;
      }
      .data-table th {
        font-size: 0.6rem;
        letter-spacing: 0.8px;
      }
      .time-column {
        font-size: 0.7rem;
      }
    }

    ::-webkit-scrollbar { width: 6px; }
    ::-webkit-scrollbar-track { background: #0b0f1a; }
    ::-webkit-scrollbar-thumb { background: #2f4160; border-radius: 12px; }
    ::-webkit-scrollbar-thumb:hover { background: #00f0b0; }
  </style>
</head>
<body>

<!-- NAV -->
<nav class="glass-nav">
  <div class="d-flex justify-content-between align-items-center w-100 flex-wrap gap-3">
    <div class="nav-brand">
      <i class="fas fa-bolt"></i>
      <span>EV·EDGE AI</span>
      <span style="font-weight: 300; font-size: 0.85rem; color: #8ab3d0; letter-spacing: 1px; -webkit-text-fill-color: #8ab3d0;">history</span>
    </div>
    <div class="d-flex gap-2">
      <a href="index.php" class="btn-glass">
        <i class="fas fa-arrow-left"></i> Dashboard
      </a>
    </div>
  </div>
</nav>

<!-- MAIN -->
<div class="main-container">
  <div class="hero-section">
    <h1 class="hero-title">📊 Historical Data Analytics</h1>
    <div class="hero-sub"><i class="fas fa-microchip"></i>  edge intelligence · EV industry · realtime</div>
  </div>

  <div class="table-container">
    <?php if (mysqli_num_rows($result) > 0): ?>
    <div class="table-responsive">
      <table class="data-table">
        <thead>
          <tr>
            <th>ID</th>
            <th>Temp</th>
            <th>Pressure</th>
            <th>Humidity</th>
            <th>Current</th>
            <th>Gas</th>
            <th>Motor Fault</th>
            <th>Toxic Gas</th>
            <th>High Temp</th>
                        <th>Vibration</th>

            <th>Reading Time</th>
          </tr>
        </thead>
        <tbody>
          <?php 
          $i = 1;
          while ($row = mysqli_fetch_assoc($result)):
            $motorDisplay = getStatusDisplay($row['value6']);
            $toxicDisplay = getToxicDisplay($row['value7']);
            $tempDisplay = getTempDisplay($row['value8']);
          ?>
          <tr>
            <td class="id-column"><?= htmlspecialchars($i) ?></td>
            <td>
              <span class="value-display"><?= htmlspecialchars($row['value1'] ?? '--') ?></span>
              <span class="unit-display">°C</span>
            </td>
            <td>
              <span class="value-display"><?= htmlspecialchars($row['value2'] ?? '--') ?></span>
              <span class="unit-display">hPa</span>
            </td>
            <td>
              <span class="value-display"><?= htmlspecialchars($row['value3'] ?? '--') ?></span>
              <span class="unit-display">%</span>
            </td>
            <td>
              <span class="value-display"><?= htmlspecialchars($row['value4'] ?? '--') ?></span>
              <span class="unit-display">A</span>
            </td>
            <td>
              <span class="value-display"><?= htmlspecialchars($row['value5'] ?? '--') ?></span>
            </td>
            <td>
              <span class="status-display"><?= htmlspecialchars($motorDisplay) ?></span>
            </td>
            <td>
              <span class="status-display"><?= htmlspecialchars($toxicDisplay) ?></span>
            </td>
            <td>
              <span class="status-display"><?= htmlspecialchars($tempDisplay) ?></span>
            </td>
             <td>
              <span class="value-display"><?= htmlspecialchars($row['value9'] ?? '--') ?></span>
            </td>
            <td class="time-column"><?= htmlspecialchars($row['reading_time'] ?? '--') ?></td>
          </tr>
          <?php 
          $i++;
          endwhile; ?>
        </tbody>
      </table>
    </div>
    <?php else: ?>
    <div class="no-data">
      <i class="fas fa-database"></i>
      <p>No historical data available yet.</p>
      <p style="font-size: 0.85rem; color: #3a5270; margin-top: 0.5rem;">Data will appear here once sensors start transmitting.</p>
    </div>
    <?php endif; ?>
  </div>

  <div class="copyright">
    <i class="fas fa-shield-alt"></i>  Edge AI safety & predictive maintenance · EV industry
  </div>
</div>

<!-- Bootstrap JS -->
<script src="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/js/bootstrap.bundle.min.js"></script>
</body>
</html>