# Guarding the Mona Lisa

##### A Design with Microprocessors (DMP) Laboratory Project

## Overview

The *Mona Lisa*, displayed at the Louvre Museum in Paris, attracts thousands of visitors who come to admire and photograph one of the world's most famous paintings. With so many people passing by every day, protecting such a valuable piece of art requires a reliable security system.

## System Functionality

### 1. Proximity Detection

The system establishes two security perimeters around the painting:

- **Warning Zone:** When a visitor approaches within `x` meters of the painting, an infrared (IR) sensor detects their presence and activates a warning LED.
- **Restricted Zone:** If the visitor moves closer, crossing the inner perimeter at `y` meters beyond the warning threshold, a buzzer is activated to signal a security breach.

### 2. Guard Authentication

When the alarm is triggered, a security guard must investigate the situation and verify that the painting is safe.

- The guard scans an authorized NFC keycard to deactivate the alarm.
- If the guard fails to authenticate within `s` seconds, the system escalates the security response.
- A seven-segment display (SSD) shows the remaining time before escalation.

### 3. Painting Removal Detection

A separate IR sensor monitors the painting itself to detect if it has been removed from its designated position.

If the painting is detected as missing, the system immediately initiates an emergency response:

- The buzzer sounds at a higher intensity to indicate a critical security breach.
- Wireless communication via an ESP32 module simulates automatically notifying the police.
- A miniature servo motor closes the museum entrances, simulating an automated lockdown.

The emergency response is also triggered if the guard fails to authenticate within the allotted time.


