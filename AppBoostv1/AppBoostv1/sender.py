import socket
import threading
import tkinter as tk
from tkinter import messagebox

HOST = '127.0.0.1'
PORT = 1883

clients = []  # list of connected clients


def handle_client(conn, addr, log_box):
    log_box.insert(tk.END, f"[INFO] Connected: {addr}\n")
    log_box.see(tk.END)
    clients.append(conn)
    try:
        while True:
            data = conn.recv(1024)
            if not data:
                break
    except Exception as e:
        log_box.insert(tk.END, f"[ERROR] {e}\n")
    finally:
        log_box.insert(tk.END, f"[INFO] Disconnected: {addr}\n")
        clients.remove(conn)
        conn.close()


def start_server(log_box):
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind((HOST, PORT))
    server.listen()
    log_box.insert(tk.END, f"[SERVER] Listening on {HOST}:{PORT}\n")
    log_box.see(tk.END)
    while True:
        conn, addr = server.accept()
        threading.Thread(target=handle_client, args=(conn, addr, log_box), daemon=True).start()


def send_message(entry, log_box):
    msg = entry.get().strip()
    if not msg:
        messagebox.showwarning("Empty Message", "Please enter a message first!")
        return
    if not clients:
        messagebox.showwarning("No Clients", "No C++ receiver connected yet.")
        return

    for c in clients:
        try:
            c.sendall(msg.encode('utf-8'))
        except Exception as e:
            log_box.insert(tk.END, f"[ERROR] Failed to send: {e}\n")
            log_box.see(tk.END)

    log_box.insert(tk.END, f"[SENT] {msg}\n")
    log_box.see(tk.END)
    entry.delete(0, tk.END)


def start_tkinter():
    root = tk.Tk()
    root.title("EQMX Python Sender (Tkinter)")

    frame = tk.Frame(root, padx=10, pady=10)
    frame.pack()

    tk.Label(frame, text="Message to Send:").pack(anchor='w')

    entry = tk.Entry(frame, width=80)
    entry.pack(pady=5)
    entry.insert(0, "IDCodeAppariel=Q04555581 IDClient=99999990 arg=1310 IDPARTITION=3")

    log_box = tk.Text(frame, width=80, height=20, bg="#111", fg="#0f0")
    log_box.pack(pady=5)

    send_btn = tk.Button(frame, text="Send Message", command=lambda: send_message(entry, log_box))
    send_btn.pack(pady=5)

    threading.Thread(target=start_server, args=(log_box,), daemon=True).start()

    root.mainloop()


if __name__ == "__main__":
    start_tkinter()
