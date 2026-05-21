# Supply Chain Network Manager

## Project Overview
A system to optimize the flow of goods between manufacturing plants and warehouses.
Built with a C++ backend (HTTP API) and an HTML/Tailwind CSS/JS frontend.

---

## Technology Stack

| Layer    | Technology                          |
|----------|-------------------------------------|
| Backend  | C++ (standard C++17, no frameworks) |
| Frontend | HTML5, Tailwind CSS (CDN), plain JS |
| API      | Simple HTTP server via C++ sockets  |
| Data     | In-memory (no external DB)          |

---

## DSA Implementations

| Concept          | Usage in Project                                                        |
|------------------|-------------------------------------------------------------------------|
| Graph            | Warehouses = nodes, transit routes = weighted edges                     |
| Prim's Algorithm | Builds Minimum Spanning Tree to minimize infrastructure cost             |
| BFS              | Evaluates distribution reach from a selected central warehouse          |
| AVL Tree         | Tracks SKU inventory per warehouse (O(log n) insert/search/update)      |
| Stack            | Models deep-lane pallet rack storage (LIFO push/pop per rack lane)      |

---

## File Structure

```
Dsa lab/
├── CLAUDE.md                        # Project documentation (this file)
│
├── backend/
│   ├── main.cpp                     # Entry point, HTTP server loop
│   ├── server.hpp / server.cpp      # Raw socket HTTP server (GET/POST routing)
│   │
│   ├── models/
│   │   ├── warehouse.hpp            # Warehouse struct (id, name, location)
│   │   └── route.hpp                # Route struct (src, dst, cost/distance)
│   │
│   ├── ds/
│   │   ├── graph.hpp / graph.cpp    # Adjacency-list graph + Prim's + BFS
│   │   ├── avl_tree.hpp / avl_tree.cpp  # AVL tree for SKU inventory
│   │   └── stack.hpp                # Templated stack for pallet rack (LIFO)
│   │
│   ├── api/
│   │   ├── warehouse_api.hpp / warehouse_api.cpp   # CRUD for warehouses
│   │   ├── route_api.hpp    / route_api.cpp        # CRUD for routes
│   │   ├── inventory_api.hpp / inventory_api.cpp   # SKU inventory endpoints
│   │   ├── rack_api.hpp     / rack_api.cpp         # Pallet rack stack endpoints
│   │   └── network_api.hpp  / network_api.cpp      # MST (Prim) + BFS endpoints
│   │
│   └── utils/
│       ├── json_helper.hpp          # Minimal JSON serialiser/parser (no libs)
│       └── response.hpp             # HTTP response builder helpers
│
└── frontend/
    ├── index.html                   # Main SPA shell (Tailwind CDN)
    ├── css/
    │   └── style.css                # Custom CSS (animations, overrides)
    └── js/
        ├── api.js                   # All fetch() calls to backend
        ├── graph.js                 # Canvas-based network visualisation
        ├── inventory.js             # AVL inventory UI logic
        ├── rack.js                  # Pallet rack LIFO UI logic
        └── app.js                   # Page routing, event wiring, init
```

---

## API Endpoints (Backend → Frontend Contract)

### Warehouses
| Method | Path                        | Body / Params            | Response                  |
|--------|-----------------------------|--------------------------|---------------------------|
| GET    | /api/warehouses             | —                        | JSON array of warehouses  |
| POST   | /api/warehouses             | `{id,name,location}`     | Created warehouse JSON    |
| DELETE | /api/warehouses/{id}        | —                        | `{success:true}`          |

### Routes
| Method | Path                        | Body / Params            | Response                  |
|--------|-----------------------------|--------------------------|---------------------------|
| GET    | /api/routes                 | —                        | JSON array of routes      |
| POST   | /api/routes                 | `{src,dst,cost}`         | Created route JSON        |
| DELETE | /api/routes/{src}/{dst}     | —                        | `{success:true}`          |

### Network Algorithms
| Method | Path                        | Body / Params            | Response                                  |
|--------|-----------------------------|--------------------------|-------------------------------------------|
| GET    | /api/mst                    | —                        | MST edges + total cost (Prim's)           |
| GET    | /api/bfs/{warehouseId}      | —                        | BFS traversal order + reachable nodes     |

### Inventory (AVL Tree per warehouse)
| Method | Path                                    | Body                     | Response                  |
|--------|-----------------------------------------|--------------------------|---------------------------|
| GET    | /api/inventory/{warehouseId}            | —                        | All SKUs sorted           |
| POST   | /api/inventory/{warehouseId}            | `{sku,quantity}`         | Updated inventory entry   |
| GET    | /api/inventory/{warehouseId}/{sku}      | —                        | SKU quantity              |
| DELETE | /api/inventory/{warehouseId}/{sku}      | —                        | `{success:true}`          |

### Pallet Rack (Stack per warehouse)
| Method | Path                                | Body            | Response                   |
|--------|-------------------------------------|-----------------|----------------------------|
| GET    | /api/rack/{warehouseId}             | —               | Current rack stack (LIFO)  |
| POST   | /api/rack/{warehouseId}/push        | `{palletId}`    | New stack state            |
| POST   | /api/rack/{warehouseId}/pop         | —               | Popped pallet + new state  |

---

## Frontend Pages / Sections

1. **Dashboard** — summary cards: warehouse count, route count, total MST cost
2. **Network Map** — canvas graph visualisation with MST highlight overlay
3. **BFS Explorer** — select source warehouse, show BFS reach step-by-step
4. **Inventory Manager** — per-warehouse SKU table with add/search/delete
5. **Pallet Rack** — visual stack per warehouse, push/pop pallets

---

## Coding Standards

- C++17 standard; no third-party libraries
- All backend classes in `.hpp`/`.cpp` pairs; no logic in headers except templates
- Frontend JS: vanilla ES6 modules; no jQuery or React
- CSS: Tailwind utility classes in HTML; custom overrides only in `style.css`
- Naming: `snake_case` for C++ identifiers, `camelCase` for JS, `kebab-case` for CSS classes
- Each file has a single responsibility (no mixed concerns)
- HTTP server listens on port **8080** by default

---

## Build & Run

```bash
# Backend (Windows / MinGW or MSVC)
cd backend
g++ -std=c++17 -o supply_chain main.cpp server.cpp ds/graph.cpp ds/avl_tree.cpp api/*.cpp utils/*.cpp -lws2_32
supply_chain.exe

# Frontend
# Open frontend/index.html in a browser (no build step needed)
# Make sure backend is running on localhost:8080
```
