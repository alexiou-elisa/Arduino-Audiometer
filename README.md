# Arduino-Audiometer
An affordable, Arduino-based diagnostic tool designed for basic hearing evaluations and pure-tone audiometry.

# Project Overview
This project presents a low-cost audiometer built on the Arduino UNO R3 platform. It generates pure tones at selectable frequencies and sound levels to create left and right ear audiograms. While the results are qualitative due to relative PWM sound levels rather than calibrated dB HL, the system is highly effective for educational purposes, prototyping, and detecting general hearing trends.

# Features
**Frequency Range:** Covers 125 Hz, 250 Hz, 500 Hz, 1000 Hz, 2000 Hz, and 4000 Hz.<br/> <br/>
**Dual Visualization:** Results are displayed in real-time on the PC Serial Monitor and summarized on the LED Matrix.<br/> <br/>
**Interactive Testing:** The system doubles the sound level if a tone isn't perceived and advances to the next frequency once confirmed by the user.<br/> <br/>

# Components
Arduino UNO R3<br/>
3.5mm audio jack<br/>
LED Matrix 32x8<br/> 
Push buttons


# Schematic
<img width="495" height="606" alt="image" src="C:\Users\alexi\OneDrive - University of Patras\Έγγραφα\Paper_for_journal\Figures\Figure_5_Layout600.png" />

# Disclaimer
It is an educational tool NOT a clinical replacement
