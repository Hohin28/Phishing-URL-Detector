from flask import Flask, render_template, request
import subprocess

app = Flask(__name__)
@app.route("/", methods=["GET", "POST"])
def index():
    verdict = ""
    score = ""
    bg_class = "safe"   # default background

    if request.method == "POST":
        url = request.form["url"]

        # Run C++ detector
        process = subprocess.Popen(
            ["../detector"],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )
        output, _ = process.communicate(url + "\nexit\n")


        # Parse output
        for line in output.splitlines():
            if "Risk Score" in line:
                score = line.split(":")[1].strip()

            if "Verdict" in line:
                verdict = line.split(":")[1].strip()

        # Decide background based on risk score
        if score.isdigit() and int(score) >= 60:
            bg_class = "danger"
        else: bg_class = "safe"

    return render_template(
        "index.html",
        verdict=verdict,
        score=score,
        bg_class=bg_class
    )

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
