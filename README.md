# 🔬 Portable Non-Contact Surface Roughness Measuring Device

### 📘 Overview
This project presents the design and development of a **portable non-contact surface roughness measuring device** based on **optical reflection principles**.  
Unlike traditional stylus-based profilometers that physically trace a surface and may cause scratches or damage, this device uses a **laser and light sensor** to measure surface texture **without any contact**.  
It offers a compact, low-cost, and non-destructive solution suitable for **in-situ** or **on-site quality inspection** in manufacturing environments.

---

## ⚙️ Working Principle

The system operates based on **specular and diffuse reflection phenomena**:

- **Smooth surfaces** reflect light uniformly in one direction (specular reflection).
- **Rough surfaces** scatter light in many directions due to micro-peaks and valleys (diffuse reflection).  
  → **Higher roughness → More scattering → Lower reflected intensity detected by the sensor.**

The relationship between surface roughness and reflected light intensity follows the optical scattering equation:

\[
\frac{I_p}{I_o} = \exp{\left[-\left(\frac{4\pi \sigma \cos \theta}{\lambda}\right)^2\right]}
\]

Where:
| Symbol | Meaning |
|---------|----------|
| \( I_p \) | Measured reflected light intensity (lux) |
| \( I_o \) | Incident light intensity |
| \( \sigma \) | RMS surface roughness |
| \( \theta \) | Laser incident angle (75°) |
| \( \lambda \) | Wavelength of laser (650 nm) |

From this, the average surface roughness (**Ra**) is calculated as:

\[
Ra = \frac{\sigma}{1.11}
\]

---

## 🧩 Hardware Components

| Component | Description |
|------------|-------------|
| **Keyes KY-008 Laser Module** | Light source that illuminates the surface |
| **BH1750 Light Sensor** | Detects reflected light intensity (lux) |
| **Arduino Nano Microcontroller** | Processes data and performs roughness calculations |
| **0.96" I2C OLED Display** | Displays real-time Ra readings |
| **5V Power Supply** | Powers all components |
| **Metal Surface Sample** | Test specimen for measurement |

---

## 🔁 System Block Diagram

```mermaid
flowchart LR
    A[Power Source (5V)] --> B[Laser Diode]
    B --> C[Reflected Light Sensor (BH1750)]
    C --> D[Arduino Microcontroller]
    D --> E[LCD Display (Ra Output)]
    F[Laser shines onto metal surface] -.-> B
