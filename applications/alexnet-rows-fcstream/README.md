# AlexNet, row streaming, fc layers split, fc6 streamed

Same as `applications/alexnet-rows-fcsplit` (every conv layer streaming row by row; fc6, fc7 and fc8
split over 8, 4 and 4 fc tasks), but fc6 starts on pool5 before conv5 ends:

- **j5** (`join_pe.h`): keeps pool5 as `[H][C][W]`, like the other joins, and sends every f6 each
  pooled row whole (256 channels x 6 columns, 6 KB) as soon as it is pooled: 6 messages per f6
  instead of one 36 KB message after the last row. The bytes are the same.
- **fc6 task `f6_i`** (`fc_pe.h`): for each pooled row h, computes the partial sums of its 512
  output neurons over that row's 1536 inputs with that row's weights, and adds them up (`fc6` and
  `acc6` compute rows); the shift, bias and relu come after the last row. Its weights are written
  per row, `[H][512][C*W]` (`gen_slices.py --fc6-rows`), so row h's weights are one contiguous
  `[512][1536]` matrix and the kernels (`fc`, `add`) are unchanged.
- **fc7, fc8, the end of the app and the checksums** are as in alexnet-rows-fcsplit. The sums are
  wrapping int32, so adding fc6 up row by row gives the same results: the checksums must match
  `applications/alexnet`.

The f6 tasks now compute while the conv tasks of their PEs still run. The app uses the
alexnet-rows-fcsplit testcases (46 tasks + mapper_task, 3 tasks/PE, 32 MiB pages,
`sim/config/testcase_4x4_alexnet_fcsplit_*.yaml`) and its mapping.

## Generating the headers

`params/` and `dataset/` are not tracked. They are the same as alexnet-rows-fcsplit's, except the
fc6 weights (`--fc6-rows`). To generate them:

```
cd Memphis-V/applications/alexnet-rows-fcstream
make headers PYTHON=<python with torch, torchvision, numpy>
```

The first run downloads ImageNetV2 (about 2.4 GB) and the AlexNet weights.
