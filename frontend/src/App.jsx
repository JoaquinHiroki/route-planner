import React, { useState } from 'react';
import MapComponent from './components/MapComponent';
import axios from 'axios';

function App() {
    const [origin, setOrigin] = useState(null);
    const [destination, setDestination] = useState(null);
    const [route, setRoute] = useState(null);
    const [mode, setMode] = useState('origin');
    const [loading, setLoading] = useState(false);
    const [error, setError] = useState(null);
    const [stats, setStats] = useState(null);
    const [voronoiData, setVoronoiData] = useState(null);
    const [showVoronoi, setShowVoronoi] = useState(false);

    const handleCalculateRoute = async () => {
        if (!origin || !destination) {
            setError("Por favor selecciona origen y destino.");
            return;
        }
        setLoading(true);
        setError(null);
        try {
            const response = await axios.post('http://127.0.0.1:8000/route', {
                origin: [origin.lat, origin.lng],
                destination: [destination.lat, destination.lng],
                weight: 'travel_time'
            });
            setRoute(response.data.route);
            setStats({
                algorithm: response.data.algorithm,
                points: response.data.route.length,
                distance: response.data.total_distance_meters,
                type: 'normal'
            });
        } catch (err) {
            setError("Error al calcular la ruta. " + (err.response?.data?.detail || err.message));
        } finally {
            setLoading(false);
        }
    };

    const handleEmergency = async () => {
        if (!origin) {
            setError("Por favor selecciona tu ubicación (Origen) primero.");
            return;
        }
        setLoading(true);
        setError(null);
        try {
            const response = await axios.post('http://127.0.0.1:8000/emergency', {
                lat: origin.lat,
                lon: origin.lng
            });
            setRoute(response.data.route);
            setDestination({ lat: response.data.route[response.data.route.length - 1][0], lng: response.data.route[response.data.route.length - 1][1] });
            setStats({
                algorithm: "Nearest Hospital + A*",
                points: response.data.route.length,
                distance: response.data.total_distance_meters || 0,
                type: 'emergency'
            });
        } catch (err) {
            setError("Error al buscar ruta de emergencia. " + (err.response?.data?.detail || err.message));
        } finally {
            setLoading(false);
        }
    };

    const toggleVoronoi = async () => {
        if (!showVoronoi && !voronoiData) {
            setLoading(true);
            try {
                const response = await axios.get('http://127.0.0.1:8000/hospitals');
                setVoronoiData(response.data);
            } catch (err) {
                setError("Error al cargar hospitales. " + (err.response?.data?.detail || err.message));
            } finally {
                setLoading(false);
            }
        }
        setShowVoronoi(!showVoronoi);
    };

    return (
        <div className="flex h-screen w-screen bg-gray-100 font-sans">
            {/* Sidebar */}
            <div className="w-96 bg-white shadow-xl z-10 flex flex-col p-6 space-y-6">
                <h1 className="text-2xl font-bold text-gray-800">
                    Planeador de rutas y emergencias
                </h1>

                <div className="space-y-4">
                    <div className={`p-4 rounded-lg border-2 cursor-pointer transition-all ${mode === 'origin' ? 'border-blue-500 bg-blue-50' : 'border-gray-200 hover:border-blue-300'}`}
                        onClick={() => setMode('origin')}>
                        <label className="block text-sm font-medium text-gray-700 mb-1">Origen</label>
                        <div className="flex items-center gap-2 text-gray-600">
                            <span>{origin ? `${origin.lat.toFixed(4)}, ${origin.lng.toFixed(4)}` : 'Selecciona en el mapa'}</span>
                        </div>
                    </div>

                    <div className={`p-4 rounded-lg border-2 cursor-pointer transition-all ${mode === 'destination' ? 'border-blue-500 bg-blue-50' : 'border-gray-200 hover:border-blue-300'}`}
                        onClick={() => setMode('destination')}>
                        <label className="block text-sm font-medium text-gray-700 mb-1">Destino</label>
                        <div className="flex items-center gap-2 text-gray-600">
                            <span>{destination ? `${destination.lat.toFixed(4)}, ${destination.lng.toFixed(4)}` : 'Selecciona en el mapa'}</span>
                        </div>
                    </div>
                </div>

                <div className="flex gap-3">
                    <button
                        onClick={handleCalculateRoute}
                        disabled={loading}
                        className="flex-1 bg-blue-600 hover:bg-blue-700 text-white py-3 rounded-lg font-semibold transition-colors disabled:opacity-50 flex justify-center items-center gap-2"
                    >
                        {loading ? 'Calculando...' : 'Calcular Ruta'}
                    </button>

                    <button
                        onClick={handleEmergency}
                        disabled={loading}
                        className="flex-1 bg-red-500 hover:bg-red-600 text-white py-3 rounded-lg font-semibold transition-colors disabled:opacity-50 flex justify-center items-center gap-2"
                    >
                        Emergencia
                    </button>
                </div>

                <button
                    onClick={toggleVoronoi}
                    className={`w-full py-3 rounded-lg font-semibold transition-colors flex justify-center items-center gap-2 ${showVoronoi ? 'bg-orange-500 hover:bg-orange-600 text-white' : 'bg-gray-200 hover:bg-gray-300 text-gray-700'}`}
                >
                    {showVoronoi ? 'Ocultar Hospitales (Voronoi)' : 'Ver Hospitales (Voronoi)'}
                </button>

                {error && (
                    <div className="p-4 bg-red-50 text-red-700 rounded-lg border border-red-200 text-sm">
                        {error}
                    </div>
                )}

                {stats && (
                    <div className="p-4 bg-green-50 text-green-800 rounded-lg border border-green-200">
                        <h3 className="font-semibold mb-2">
                            {stats.type === 'emergency' ? 'Ruta a hospital más cercano' : 'Detalles de la Ruta'}
                        </h3>
                        <p className="text-sm">Distancia: <span className="font-bold">{(stats.distance / 1000).toFixed(2)} km</span></p>
                        <p className="text-xs text-gray-500 mt-1">({stats.points} nodos)</p>
                    </div>
                )}

            </div>

            {/* Map Area */}
            <div className="flex-1 relative">
                <MapComponent
                    route={route}
                    origin={origin}
                    destination={destination}
                    setOrigin={setOrigin}
                    setDestination={setDestination}
                    mode={mode}
                    voronoiData={showVoronoi ? voronoiData : null}
                />
            </div>
        </div>
    );
}

export default App;
