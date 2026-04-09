# 🛡 Real-Time Phishing URL Detector

A cybersecurity-focused URL analysis system that detects phishing links using a **rule-based risk scoring engine**, integrated with a Flask web interface.

---

## 🎯 What It Does

Given a URL like:

http://secure-login-facebook.com

The system outputs:

* Verdict → SAFE / SUSPICIOUS / PHISHING
* Risk Score → numerical value
* Explanation → why it is risky

---

## 🧠 Detection Approach

This project uses a **Weighted Rule-Based Scoring System**

Each suspicious feature adds points:

| Feature             | Points |
| ------------------- | ------ |
| No HTTPS            | +20    |
| IP Address          | +30    |
| Suspicious keywords | +10    |
| Too many dots       | +15    |
| URL shortener       | +25    |
| Long URL            | +10    |

### Final Classification:

* 0–20 → SAFE
* 21–50 → SUSPICIOUS
* 51+ → PHISHING

---

## ⚙️ System Architecture

User Input (Browser)
↓
Flask Backend (Python)
↓
C++ Detection Engine
↓
Risk Score + Verdict
↓
Displayed in UI

---

## 🧩 Tech Stack

* C++ → Detection engine
* Python Flask → Backend server
* HTML/CSS → UI

---

## 🚀 How to Run

### Compile detector

g++ main.cpp -o detector

### Setup Python

python3 -m venv venv
pip install flask

### Run server

cd web
python app.py

Open:
http://localhost:5000

---

## 📸 Demo

(Add screenshot later)

---

## ⚠️ Limitations

* Rule-based → not adaptive like ML
* No WHOIS / DNS checks
* Cannot detect advanced phishing

---

## 🔮 Future Improvements

* Add ML-based detection
* Integrate domain reputation APIs
* Add browser extension

---

## 👨‍💻 Author

Hohin – B.Tech Cybersecurity Student
