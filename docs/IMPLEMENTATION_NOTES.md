# Implementation notes

## Provenance

The C++ source is transcribed from Communication Technologies Laboratory Experiment 3, pages 3–8. Only PDF whitespace has been normalized; program logic is unchanged. Terminal screenshots are extracted from pages 10–11. The CSV is transcribed from those terminal screenshots, not the illustrative comparison table on pages 9–10. The supplied GUI image (page 12) is a visual reference only; no GUI source was provided, and its values and queue options do not establish simulation results.

## Reproduction

Copy `src/qos_multimedia.cc` to the `scratch/` directory of an ns-3 installation with the modules used by the program. From the ns-3 root, run:

```sh
./ns3 run "scratch/qos_multimedia --queue=Fifo"
./ns3 run "scratch/qos_multimedia --queue=FqCoDel"
```

The original ns-3 version is not specified. The extracted source has not been independently built or run. The recorded screenshots show runs of the original experiment.

## Interpretation and limitations

- The code uses a point-to-point IP topology, not an LTE/EPC radio network. It implements FIFO and FQ-CoDel selection, not Priority Queuing or WFQ.
- Both terminal runs report identical metrics; no improvement is established.
- `tch.Install(d3.Get(1))` installs the selected queue discipline at the receiver-side device. For forward traffic the intended egress queue is on the router-side device (`d3.Get(0)`). A future controlled experiment should check/remove any default root queue on that device before installing the selected discipline, confirm queue placement, then rerun both cases under identical conditions.
- The code measures throughput, mean delay and FlowMonitor lost-packet counts. It does not calculate jitter. Throughput uses received IP bytes over the measured flow interval, not application payload rate.
- In future runs, guard against a zero or invalid flow duration before calculating throughput and allow enough time for in-flight packets to drain. Do not assume that every unreceived packet has already been classified as lost by FlowMonitor.
- The illustrative numerical values in the written report and GUI do not match the terminal comparison. They are not included in the recorded CSV.

## Recorded flows

Flow 1 is the background source (10.1.2.1); flow 2 is the multimedia source (10.1.1.1). Both target 10.1.3.2. The recorded CSV and screenshots provide the original evidence; the results have not been independently reproduced.
