# How to Run the Supply Chain Network Manager

---

## Requirements

- **Windows** (the backend uses WinSock2 which is Windows-only)
- **g++ with C++17 support** — install via [MinGW-w64](https://www.mingw-w64.org/) or [MSYS2](https://www.msys2.org/)
- A modern web browser (Chrome, Firefox, Edge)

### Check if g++ is installed

Open a terminal (CMD or PowerShell) and run:

```
g++ --version
```

If you see a version number, you are ready. If not, install MinGW-w64 first.

---

## Step 1 — Build the Backend

Open a terminal in the **`backend`** folder:

```
cd "c:\Users\PMLS\Desktop\final labs\Dsa lab\backend"
```

Run this single compile command:

```
g++ -std=c++17 -o supply_chain main.cpp server.cpp ds/graph.cpp ds/avl_tree.cpp api/warehouse_api.cpp api/route_api.cpp api/inventory_api.cpp api/rack_api.cpp api/network_api.cpp -lws2_32
```

If it compiles without errors, you will see a file called `supply_chain.exe` in the `backend` folder.

---

## Step 2 — Start the Backend

In the same terminal, run:

```
supply_chain.exe
```

You should see:

```
Seed data loaded: 4 warehouses, 5 routes
Supply Chain API running on http://localhost:8080
```

Leave this terminal open. The backend keeps running until you close it (Ctrl+C).

---

## Step 3 — Open the Frontend

Open the file `frontend/index.html` in your browser.

- In File Explorer: double-click `index.html`
- Or drag `index.html` into a browser window

The app will connect to `http://localhost:8080` automatically.

---

## Verify It Works

After opening the frontend you should see:

- **Dashboard** — shows 4 warehouses and 5 routes loaded from seed data
- **Network Map** — canvas graph with the 4 warehouses and routes drawn
- **BFS Explorer** — select a warehouse and click Run BFS
- **Inventory Manager** — select a warehouse to see its SKU list
- **Pallet Rack** — select a warehouse to see its pallet stack

---

## Troubleshooting

| Problem | Fix |
|---|---|
| `g++ not found` | Install MinGW-w64 and add it to your PATH |
| `bind() failed on port 8080` | Another app is using port 8080 — close it, or change the port in `main.cpp` (`run_server(state, 8080)`) and recompile |
| Frontend shows no data | Make sure `supply_chain.exe` is still running in the terminal |
| Browser blocks the request (CORS) | The backend already sends CORS headers — make sure you open `index.html` as a file, not through another server on a different port |
| Compile errors about structured bindings | Make sure you are using `-std=c++17` (C++17 is required) |

---

## Recompile After Changes

If you edit any `.cpp` file, re-run the same compile command in Step 1, then restart `supply_chain.exe`.

---

## Quick Reference

```
# 1. Build
cd backend
g++ -std=c++17 -o supply_chain main.cpp server.cpp ds/graph.cpp ds/avl_tree.cpp api/warehouse_api.cpp api/route_api.cpp api/inventory_api.cpp api/rack_api.cpp api/network_api.cpp -lws2_32

# 2. Run
supply_chain.exe

# 3. Open frontend
# Double-click frontend/index.html in File Explorer
```
