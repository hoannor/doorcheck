import serial
import tkinter as tk
from datetime import datetime

PORT = "COM4"
BAUDRATE = 9600

ser = serial.Serial(PORT, BAUDRATE, timeout=1)

root = tk.Tk()
root.title("RFID Library Access Monitor")
root.geometry("800x500")

# tiêu đề
title = tk.Label(
    root,
    text="RFID Access Monitoring System",
    font=("Arial", 18, "bold")
)
title.pack(pady=10)

# trạng thái hiện tại
status_label = tk.Label(
    root,
    text="Quet the...",
    font=("Arial", 16),
    relief="solid",
    width=40,
    height=2
)
status_label.pack(pady=10)

# khung log
log_box = tk.Text(root, height=18, width=90)
log_box.pack(padx=10, pady=10)

def update_log():
    if ser.in_waiting:
        data = ser.readline().decode(errors="ignore").strip()

        if data:
            timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

            # cập nhật trạng thái
            if "GRANTED" in data:
                status_label.config(
                    text="Dong Y",
                    bg="lightgreen"
                )
            elif "DENIED" in data:
                status_label.config(
                    text="Khong Dong Y",
                    bg="lightcoral"
                )

            # thêm vào log
            log_box.insert(
                tk.END,
                f"[{timestamp}] {data}\n"
            )
            log_box.see(tk.END)

    root.after(300, update_log)

update_log()
root.mainloop()