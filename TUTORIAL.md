# Route Planner Platform - Tutorial

## Prerequisites
- Python 3.9+
- Node.js & npm
- C++ Compiler (clang/gcc)

## Installation

### 1. Backend Setup
The backend handles the map data, pathfinding algorithms (C++), and the API.

1.  Navigate to the project root:
    ```bash
    cd /Users/joaquinhirokicampos/Desktop/FINAL-PROJECT-ALGORITHMS
    ```

2.  Install Python dependencies:
    ```bash
    pip install -r backend/requirements.txt
    ```

3.  Build the C++ extension (Critical step for performance):
    ```bash
    python3 setup.py build_ext --inplace
    ```
    *This compiles the KD-Tree and Pathfinding algorithms.*

4.  Start the Backend Server:
    ```bash
    python3 -m uvicorn backend.main:app --reload --port 8000
    ```
    *The server will start at `http://localhost:8000`.*

### 2. Frontend Setup
The frontend is a React application that visualizes the map and routes.

1.  Open a new terminal and navigate to the frontend directory:
    ```bash
    cd frontend
    ```

2.  Install dependencies:
    ```bash
    npm install
    ```

3.  Start the Development Server:
    ```bash
    npm run dev
    ```
    *The app will be available at `http://localhost:5173` (or similar).*

## How to Use

### 1. Route Planning
1.  Open the app in your browser (e.g., `http://localhost:5173`).
2.  **Select Origin**: Click on the "Origin" panel in the sidebar, then click a point on the map. A marker will appear.
3.  **Select Destination**: Click on the "Destination" panel, then click another point on the map.
4.  **Get Route**: Click the "Get Route" button.
    -   The app will calculate the optimal path using the C++ A* algorithm.
    -   The route will be drawn in blue.
    -   Stats (algorithm used, number of points) will be shown in the sidebar.

### 2. Emergency Mode
1.  **Select Origin**: Ensure you have selected an Origin point (your current location).
2.  **Click "Emergency"**: Click the red "Emergency" button.
3.  The system will:
    -   Find the nearest hospital using the **KD-Tree**.
    -   Calculate the fastest route to it.
    -   Display the route and set the hospital as the destination.

