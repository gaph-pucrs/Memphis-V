# AlexNet

AlexNet inference split into 46 tasks: the conv layers by input channel, the fc layers by output
neuron. Every task works one row at a time, so all layers run at once. The split is in
`alexnet_split.h`.

- **Conv tasks `cL_i`** (`conv_pe.h`): conv layer L runs on `CONV<L>_PES` tasks (3, 8, 4, 6, 4),
  each with a contiguous block of input channels. A conv task goes over its output rows in order:
  as soon as it has the input rows under output row y (rows up to y*s+K-1-p), it computes the
  partial sum of row y over its block of channels, for every output channel, and sends it to the
  layer's join. conv1's image is compiled in; the other layers get their rows from the previous
  join, one message per row with the task's block of channels.
- **Joins `jL`** (`join_pe.h`): add the conv tasks' partial sums of row y, apply the shift, bias
  and relu, and send each next-layer conv task its block of channels of every output row that is
  now complete: row y, or, after a maxpool, each pooled row whose 3x3 window ends at row y. They
  keep their output as `[H][C][W]`, so a row's block of channels is contiguous.
- **fc tasks `fL_i`** (`fc_pe.h`): fc6, fc7 and fc8 run on `FC<L>_PES` tasks (8, 4, 4), each with
  a contiguous block of output neurons over the layer's whole input: the fc, then the shift and
  bias, then the relu (none after fc8).
  - fc6 starts before conv5 ends: j5 sends every f6 each pooled row whole (256 channels x 6
    columns, 6 KB) as soon as it is pooled, and the f6 task adds up that row's partial sums with
    that row's weights. The shift, bias and relu come after the last row.
  - Every f6 sends its 512 outputs to every f7, and every f7 its 1024 outputs to every f8.
- **End:** f8_1..3 send their blocks to f8_0, which takes the class and then tells every other task
  that the app is done (`LAST` in `alexnet_split.h`), so they print their tables.
- **Checksums:** the joins print wrapping-sum checksums of their outputs; f7_0 and f8_0 hold the
  whole fc6 and fc7 outputs as their input, so they take those checksums, and f8_0 also takes
  fc8's, the class and its score.

The fc tasks share the PEs with the conv tasks, so the 46 tasks + mapper_task need 3 tasks/PE on
a 4x4 manycore.

Every measurement is one row of a per-task table (`debug.h`): each `TIMED` call, each message sent
or received and each checksum. The rows are printed as CSV lines once the app is done; the header
comment of `debug.h` documents the columns.

`definitions` in the applications YAML: `NUM_INFERENCES` (number of images) and `VECTOR: 1` (RVV
kernels, `cnn_common_vector.h`; otherwise the scalar ones, `cnn_common_scalar.h`).

## Generating the headers

`params/` (weights) and `dataset/` (input image) are not tracked. Generate them with the
[alexnet-utils](https://github.com/santosantonio1/alexnet-utils) scripts (`UTILS=<dir>`, default `../../../tools/alexnet-utils`) before building the app:

```
cd Memphis-V/applications/alexnet
make headers PYTHON=<python with torch, torchvision, numpy>
```

The conv weights are written in blocks of input channels (`gen_slices.py --pes`), the fc weights
in blocks of output neurons (`--fc-pes`), and fc6's per pool5 row (`--fc6-rows`). The first run
downloads ImageNetV2 (about 2.4 GB) and the AlexNet weights.
