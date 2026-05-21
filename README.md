# Supply Chain Network Manager

A system to optimize the flow of goods between manufacturing plants and warehouses.  
Built with a **C++ backend** (raw HTTP API) and an **HTML / Tailwind CSS / JS frontend**.

---

## What It Does

| Feature | Description |
|---|---|
| Warehouse CRUD | Add, list, and delete warehouses |
| Route CRUD | Add, list, and delete routes between warehouses |
| Minimum Spanning Tree | Finds the cheapest set of routes to connect all warehouses (Prim's algorithm) |
| BFS Explorer | Shows which warehouses are reachable from a selected warehouse |
| Inventory Manager | Track SKU stock per warehouse using an AVL tree (fast search/insert) |
| Pallet Rack | Push and pop pallets from a LIFO stack per warehouse |

---

## Data Structures Used

| Data Structure | Where It Is Used |
|---|---|
| **Graph** (adjacency list) | Warehouses = nodes, routes = weighted edges |
| **Prim's Algorithm** | Builds the Minimum Spanning Tree to minimize infrastructure cost |
| **BFS** | Finds all warehouses reachable from a starting warehouse |
| **AVL Tree** | Stores SKU inventory per warehouse — O(log n) insert/search/delete |
| **Stack** | Models deep-lane pallet rack storage — LIFO push/pop |

---

## Project Structure

```
Dsa lab/
├── README.md               ← You are here
├── HOW_TO_RUN.md           ← Step-by-step build & run guide
│
├── backend/
│   ├── main.cpp            ← Entry point + seed data
│   ├── server.hpp/.cpp     ← HTTP server (sockets) + request router
│   ├── state.hpp           ← Shared app state (all data lives here)
│   │
│   ├── models/
│   │   ├── warehouse.hpp   ← Warehouse struct {id, name, location}
│   │   └── route.hpp       ← Route struct {src, dst, cost}
│   │
│   ├── ds/
│   │   ├── graph.hpp/.cpp  ← Adjacency-list graph + Prim's MST + BFS
│   │   ├── avl_tree.hpp/.cpp ← AVL tree for SKU inventory
│   │   └── stack.hpp       ← Templated LIFO stack for pallet racks
│   │
│   ├── api/
│   │   ├── warehouse_api   ← GET/POST/DELETE /api/warehouses
│   │   ├── route_api       ← GET/POST/DELETE /api/routes
│   │   ├── inventory_api   ← GET/POST/DELETE /api/inventory/{wid}
│   │   ├── rack_api        ← GET/POST /api/rack/{wid}/push|pop
│   │   └── network_api     ← GET /api/mst  +  GET /api/bfs/{id}
│   │
│   └── utils/
│       ├── json_helper.hpp ← Simple JSON builder + parser (no external libs)
│       └── response.hpp    ← HTTP response builder (200, 400, 404, OPTIONS)
│
└── frontend/
    ├── index.html          ← Single-page app shell (Tailwind CDN)
    ├── css/style.css       ← Custom CSS overrides
    └── js/
        ├── api.js          ← All fetch() calls to the backend
        ├── graph.js        ← Canvas network visualisation
        ├── inventory.js    ← Inventory table UI
        ├── rack.js         ← Pallet rack UI
        └── app.js          ← Page routing + event wiring
```

---

## API Reference

### Warehouses
| Method | Path | Body | Response |
|---|---|---|---|
| GET | `/api/warehouses` | — | Array of warehouses |
| POST | `/api/warehouses` | `{"name":"...", "location":"..."}` | Created warehouse |
| DELETE | `/api/warehouses/{id}` | — | `{"success":true}` |

### Routes
| Method | Path | Body | Response |
|---|---|---|---|
| GET | `/api/routes` | — | Array of routes |
| POST | `/api/routes` | `{"src":1, "dst":2, "cost":500}` | Created route |
| DELETE | `/api/routes/{src}/{dst}` | — | `{"success":true}` |

### Network Algorithms
| Method | Path | Response |
|---|---|---|
| GET | `/api/mst` | MST edges + total cost |
| GET | `/api/bfs/{id}` | BFS traversal order |

### Inventory
| Method | Path | Body | Response |
|---|---|---|---|
| GET | `/api/inventory/{wid}` | — | All SKUs sorted |
| POST | `/api/inventory/{wid}` | `{"sku":"SKU-001", "quantity":50}` | Upserted entry |
| GET | `/api/inventory/{wid}/{sku}` | — | Single SKU quantity |
| DELETE | `/api/inventory/{wid}/{sku}` | — | `{"success":true}` |

### Pallet Rack
| Method | Path | Body | Response |
|---|---|---|---|
| GET | `/api/rack/{wid}` | — | Current stack |
| POST | `/api/rack/{wid}/push` | `{"palletId":"PLT-001"}` | New stack state |
| POST | `/api/rack/{wid}/pop` | — | Popped pallet + new state |

---

## Technology Stack

- **Backend:** C++17, Windows Sockets (WinSock2), no external libraries
- **Frontend:** HTML5, Tailwind CSS (CDN), plain JavaScript (ES6 modules)
- **Build:** `g++` (MinGW) or MSVC — see [HOW_TO_RUN.md](HOW_TO_RUN.md)
- **Port:** `8080` (backend), open `index.html` directly (frontend)
