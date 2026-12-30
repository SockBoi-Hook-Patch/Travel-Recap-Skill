# Trip preparation

Use Python 3.10 or later. Replace paths with local paths, keeping private files outside the skill. Use absolute paths if the working directory differs.

    python3 scripts/import_trips.py Timeline.json --year 2027 --out /private/work/candidates.json

Add --tz Europe/Paris to normalize timestamps with offsets into one zone. Otherwise preserve the local date written on each record. An epoch is interpreted as UTC unless a zone was requested. Naive timestamps keep their written dates. Split cross-year segments manually when relevant. Use the export's own offsets for multi-country itineraries.

Supported inputs include lists or semanticSegments with activity endpoints or timelinePath, legacy timelineObjects.activitySegment, GeoJSON FeatureCollection with LineString and properties.date and properties.mode, CSV and GPX track segments with a timestamp on the first point. Confirm the GPX mode. Visits are skipped. Overlapping paths and activities can describe the same trip. Candidates are not a deduplicated ledger. Review candidate dates, geometry, sources, country changes, unexplained gaps, transport and km. Remove duplicates, resolve notes and clear review only when addressed. Raw locations, Takeout variants, place-only histories, photos and free text may need manual conversion. Report unsupported data. Never treat a missing day as zero travel.

CSV columns are date,mode,from_lon,from_lat,to_lon,to_lat,km. Alternatively include a quoted route column containing JSON coordinates. Use the synthetic files in assets as references. Convert all input to the following structure.

    {
      "year": 2027, "language": "en",
      "legs": [
        {"date":"2027-04-03","mode":"plane","route":[[-3.56,40.49],[2.55,49.01]]},
        {"date":"2027-04-07","mode":"plane","reverse_of":1}
      ]
    }

- Always use [longitude,latitude] in decimal degrees. Web Mercator supports latitudes up to ±85.0511 degrees. Supply intermediate waypoints for polar or antipodal flights. Sort legs by local start date within one calendar year. Use separate plans for multiple years.
- Choose car, bus, motorbike, plane, heli, train, boat, bike, walk or other. Set optional rig to a confirmed [longitude,latitude] for a single offshore platform. Header language supports en or th, separate from chat language.
- Set km only when a source distance is trustworthy. Otherwise the script totals the supplied geometry using a spherical Earth. Two-point plane and heli routes use a great-circle estimate. For genuine road routing provide detailed geometry or use a local OSRM driving server and --router http://127.0.0.1:5000. Two-point motor trips require routing. Set via to true for motor waypoints requiring routing. Use a suitable profile or recorded track where a driving profile is inappropriate. Rail, cycling, boat and foot routes need supplied tracks for realistic paths. OSRM is not bundled.
- reverse_of counts from 1 and assumes the same route back. Prefer separate geometry for different roads. A leg's weight defaults to 1. Raise it to allocate more beats. Set source for provenance and top-level credit for user data attribution.
- Do not include addresses, employee IDs, place names or raw timestamps in a public example. A visible route can still identify an address. Redact endpoints before rendering and disclose changed totals. Save the private plan separately.
