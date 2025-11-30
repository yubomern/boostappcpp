import socket
import threading
import tkinter as tk
from datetime import datetime

HOST = '127.0.0.1'
PORT = 1883

class EQMXServer:
    def __init__(self, root):
        self.root = root
        self.root.title("EQMX Python Server")
        self.text = tk.Text(root, height=20, width=70, bg="#111", fg="#0f0")
        self.text.pack(padx=10, pady=10)
        self.start_server()

    def log(self, msg):
        self.text.insert(tk.END, f"[{datetime.now().strftime('%H:%M:%S')}] {msg}\n")
        self.text.see(tk.END)

    def start_server(self):
        server_thread = threading.Thread(target=self.run_server, daemon=True)
        server_thread.start()

    def run_server(self):
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.bind((HOST, PORT))
            s.listen()
            self.log(f"Server started on {HOST}:{PORT}")
            while True:
                conn, addr = s.accept()
                threading.Thread(target=self.handle_client, args=(conn, addr), daemon=True).start()

    def handle_client(self, conn, addr):
        self.log(f"Connection from {addr}")
        with conn:
            while True:
                data = conn.recv(1024)
                if not data:
                    break
                msg = data.decode('utf-8')
                self.log(f"Received: {msg}")
                response = f"Server ACK for: {msg}"
                conn.sendall(response.encode('utf-8'))
        self.log(f"Connection closed: {addr}")

if __name__ == "__main__":
    root = tk.Tk()
    app = EQMXServer(root)
    root.mainloop()
