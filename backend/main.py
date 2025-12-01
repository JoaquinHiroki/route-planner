from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from typing import List, Tuple
from backend.services.map_service import map_service
from backend.services.emergency_service import emergency_service

app = FastAPI(title="Route Planner API")

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

class RouteRequest(BaseModel):
    origin: Tuple[float, float]
    destination: Tuple[float, float]
    weight: str = "travel_time"

class LocationRequest(BaseModel):
    lat: float
    lon: float

@app.post("/emergency")
def get_emergency_route(request: LocationRequest):
    result = emergency_service.get_nearest_hospital_route(request.lat, request.lon)
    if "error" in result:
        raise HTTPException(status_code=400, detail=result["error"])
    return result

@app.get("/hospitals")
def get_hospitals_voronoi():
    if emergency_service.kdtree is None:
        emergency_service.initialize()
    return emergency_service.get_voronoi_polygons()

@app.on_event("startup")
async def startup_event():
    map_service.load_graph()

@app.get("/")
def read_root():
    return {"message": "Route Planner API is running"}

@app.post("/route")
def get_route(request: RouteRequest):
    result = map_service.get_shortest_path(request.origin, request.destination, request.weight)
    if "error" in result:
        raise HTTPException(status_code=400, detail=result["error"])
    return result

@app.get("/health")
def health_check():
    return {"status": "healthy", "graph_loaded": map_service.G is not None}

