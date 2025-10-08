import React, { useState } from "react";
import VehicleForm from "./components/VehicleForm";
import ResultsTable from "./components/ResultsTable";
import GanttChart from "./components/GanttChart";

export default function App() {
  const [results, setResults] = useState([]);
  return (
    <div className="p-6 text-center">
      <h1 className="text-3xl font-bold mb-4">SmartPark Simulator</h1>
      <VehicleForm setResults={setResults} />
      <ResultsTable results={results} />
      <GanttChart results={results} />
    </div>
  );
}
