import React, { useEffect, useState } from 'react';
import { MapContainer, TileLayer, Marker, Popup, Polyline, useMapEvents, useMap, Polygon, CircleMarker } from 'react-leaflet';
import 'leaflet/dist/leaflet.css';
import L from 'leaflet';

delete L.Icon.Default.prototype._getIconUrl;
L.Icon.Default.mergeOptions({
    iconRetinaUrl: 'https://cdnjs.cloudflare.com/ajax/libs/leaflet/1.7.1/images/marker-icon-2x.png',
    iconUrl: 'https://cdnjs.cloudflare.com/ajax/libs/leaflet/1.7.1/images/marker-icon.png',
    shadowUrl: 'https://cdnjs.cloudflare.com/ajax/libs/leaflet/1.7.1/images/marker-shadow.png',
});

const LocationMarker = ({ setPos, type }) => {
    useMapEvents({
        click(e) {
            setPos(e.latlng);
        },
    });
    return null;
};

const MapComponent = ({ route, origin, destination, setOrigin, setDestination, mode, voronoiData }) => {
    const center = [20.7298179, -103.4396002];

    const maxBounds = [
        [20.71, -103.47],
        [20.75, -103.41]
    ];

    return (
        <MapContainer
            center={center}
            zoom={15}
            style={{ height: '100%', width: '100%' }}
            maxBounds={maxBounds}
            minZoom={13}
        >
            <TileLayer
                url="https://{s}.basemaps.cartocdn.com/light_all/{z}/{x}/{y}{r}.png"
                attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors &copy; <a href="https://carto.com/attributions">CARTO</a>'
            />

            {voronoiData && voronoiData.polygons && voronoiData.polygons.map((poly, idx) => (
                <Polygon
                    key={idx}
                    positions={poly.polygon}
                    pathOptions={{ color: 'orange', weight: 1, fillOpacity: 0.1 }}
                />
            ))}

            {voronoiData && voronoiData.hospitals && voronoiData.hospitals.map((pos, idx) => (
                <CircleMarker
                    key={idx}
                    center={pos}
                    radius={8}
                    pathOptions={{ color: 'red', fillColor: 'red', fillOpacity: 0.8 }}
                >
                    <Popup>Hospital</Popup>
                </CircleMarker>
            ))}

            {origin && <Marker position={origin}><Popup>Origen</Popup></Marker>}
            {destination && <Marker position={destination}><Popup>Destino</Popup></Marker>}

            {route && (
                <>
                    <Polyline positions={route} color="blue" weight={5} />

                    {origin && route.length > 0 && (
                        <Polyline
                            positions={[
                                [origin.lat, origin.lng],
                                route[0]
                            ]}
                            color="gray"
                            weight={3}
                            dashArray="10, 10"
                        />
                    )}

                    {destination && route.length > 0 && (
                        <Polyline
                            positions={[
                                route[route.length - 1],
                                [destination.lat, destination.lng]
                            ]}
                            color="gray"
                            weight={3}
                            dashArray="10, 10"
                        />
                    )}
                </>
            )}

            <LocationMarker
                setPos={mode === 'origin' ? setOrigin : setDestination}
                type={mode}
            />
        </MapContainer>
    );
};

export default MapComponent;
