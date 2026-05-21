# Implementation Plan — Supply Chain Network Manager

## Phases & Checklist

---

### Phase 1 — Backend: Utils & Models
- [x] `backend/utils/json_helper.hpp`   — JSON builder + simple key extractor
- [x] `backend/utils/response.hpp`      — HTTP response string builders (200/400/404/OPTIONS)
- [x] `backend/models/warehouse.hpp`    — Warehouse struct
- [x] `backend/models/route.hpp`        — Route struct
- [x] `backend/state.hpp`               — AppState (holds all live data, passed by ref everywhere)

### Phase 2 — Backend: DSA Core
- [x] `backend/ds/stack.hpp`            — Templated LIFO stack (pallet rack)
- [x] `backend/ds/avl_tree.hpp`         — AVL tree declaration (SKU → quantity)
- [x] `backend/ds/avl_tree.cpp`         — AVL insert / remove / search / inorder
- [x] `backend/ds/graph.hpp`            — Graph declaration (adj-list, Prim, BFS)
- [x] `backend/ds/graph.cpp`            — Graph implementation

### Phase 3 — Backend: API Handlers
- [x] `backend/api/warehouse_api.hpp/.cpp`   — GET all, POST, DELETE
- [x] `backend/api/route_api.hpp/.cpp`       — GET all, POST, DELETE
- [x] `backend/api/inventory_api.hpp/.cpp`   — GET all SKUs, GET one, POST, DELETE
- [x] `backend/api/rack_api.hpp/.cpp`        — GET stack, push, pop
- [x] `backend/api/network_api.hpp/.cpp`     — MST (Prim), BFS

### Phase 4 — Backend: HTTP Server & Entry Point
- [x] `backend/server.hpp`              — Request struct + helper declarations
- [x] `backend/server.cpp`              — Winsock2 server, request parser, router
- [x] `backend/main.cpp`                — Entry point, seeded data, server start

### Phase 5 — Frontend
- [x] `frontend/index.html`             — SPA shell, Tailwind CDN, 5 section tabs
- [x] `frontend/css/style.css`          — Custom overrides, canvas, rack animation
- [x] `frontend/js/api.js`              — All fetch() calls to backend
- [x] `frontend/js/graph.js`            — Canvas graph visualisation + MST highlight
- [x] `frontend/js/inventory.js`        — AVL inventory table UI
- [x] `frontend/js/rack.js`             — Stack / pallet-rack visualisation
- [x] `frontend/js/app.js`              — Tab routing, event wiring, page init

---

## Order of Implementation

```
json_helper.hpp  →  response.hpp  →  models  →  state.hpp
         ↓
     ds/ (stack → avl_tree → graph)
         ↓
     api/ (warehouse → route → inventory → rack → network)
         ↓
     server.hpp/cpp  →  main.cpp
         ↓
     frontend (index.html → style.css → api.js → graph.js → inventory.js → rack.js → app.js)
```

---

## Key Design Decisions

| Decision | Choice | Reason |
|---|---|---|
| HTTP server | Raw Winsock2 sockets | No external libs, DSA-only constraint |
| JSON | Hand-written builder + extractor | No third-party parser |
| State | Single `AppState&` reference | Simple, no global vars |
| Graph | Undirected weighted adjacency list | Prim + BFS both need it |
| AVL key | `std::string` (SKU code) | Lexicographic ordering |
| Stack storage | `std::vector<T>` with push/pop back | O(1) amortised |
| CORS | Allow-Origin: * header | Frontend served from file:// |
| Port | 8080 | Avoids 80 privilege requirements |

---

## Build Command (MinGW/g++)

```bash
cd backend
g++ -std=c++17 -o supply_chain.exe main.cpp server.cpp \
    ds/avl_tree.cpp ds/graph.cpp \
    api/warehouse_api.cpp api/route_api.cpp \
    api/inventory_api.cpp api/rack_api.cpp api/network_api.cpp \
    -lws2_32
```

---

## Seed Data (loaded in main.cpp)
- 4 warehouses: Karachi Hub, Lahore Central, Islamabad Depot, Faisalabad Store
- 5 routes connecting them with distances (km as cost)
- 3 SKUs pre-loaded in each warehouse inventory
- 2 pallets pre-pushed in each rack
