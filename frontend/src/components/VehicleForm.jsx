import React from "react";
export default function VehicleForm({ setResults }) {
  return (
    <form className="mb-4">
      <input placeholder="Arrival Time" className="border p-2 m-2" />
      <input placeholder="Duration" className="border p-2 m-2" />
      <input placeholder="Priority" className="border p-2 m-2" />
      <button type="button" className="bg-blue-500 text-white px-4 py-2 rounded">
        Simulate
      </button>
    </form>
  );
}
