import React from "react";
export default function ResultsTable({ results }) {
  return (
    <table className="border mx-auto mt-4">
      <thead>
        <tr><th>ID</th><th>Arrival</th><th>Duration</th><th>Start</th><th>Finish</th></tr>
      </thead>
      <tbody>
        {results.map((r, i) => (
          <tr key={i}>
            <td>{r.id}</td><td>{r.arrival}</td><td>{r.duration}</td>
            <td>{r.start}</td><td>{r.finish}</td>
          </tr>
        ))}
      </tbody>
    </table>
  );
}
