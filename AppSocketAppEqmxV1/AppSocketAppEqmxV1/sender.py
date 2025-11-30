#pragma once
import socket
import tkinter as tk

def send_data():
    data = f"IDCodeAppariel={id_entry.get()} IDClient={client_entry.get()} arg={arg_entry.get()} IDPARTITION={partition_entry.get()}"
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.connect(("127.0.0.1", 1883))
    s.sendall(data.encode())
    s.close()
    print("✅ Sent:", data)

root = tk.Tk()
root.title("EQMX Python Sender")

tk.Label(root, text="IDCodeAppariel:").grid(row=0, column=0)
tk.Label(root, text="IDClient:").grid(row=1, column=0)
tk.Label(root, text="arg:").grid(row=2, column=0)
tk.Label(root, text="IDPARTITION:").grid(row=3, column=0)

id_entry = tk.Entry(root)
client_entry = tk.Entry(root)
arg_entry = tk.Entry(root)
partition_entry = tk.Entry(root)

id_entry.grid(row=0, column=1)
client_entry.grid(row=1, column=1)
arg_entry.grid(row=2, column=1)
partition_entry.grid(row=3, column=1)

tk.Button(root, text="Send", command=send_data).grid(row=4, column=0, columnspan=2, pady=10)

root.mainloop()
