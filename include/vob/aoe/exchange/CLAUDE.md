# exchange (`vob::aoexc`)

One-way async data handoff between two `EcsWorld`s, so producer and consumer never block each other.

- `EcsExchangeData.h/.cpp` — triple-buffered registry, swapped between producer and consumer without blocking either.
- `EventPool.h` — type-erased multi-type event queue, accumulated between consumer reads.
- `SimulationExchangeContext.h`, `PresentationExchangeContext.h` — an `EcsExchangeData`, named after the world that produces it.

One instance per direction; a bidirectional link between two worlds needs two.

- Each store starts from a cleared registry (context kept): the exchange is a full snapshot, so an entity or component absent from it no longer exists.
- `EntityImporter.h/.cpp` — first import part: destroys and unmaps every mapped local entity whose source entity (id + version) is absent from the snapshot, then creates and maps a local entity for every unmapped exchange entity. Every mapped source entity must therefore be exported.
- `ComponentImporter` emplaces the component when the local entity lacks it; `get`/`exclude` filters mirror `ComponentExporter`'s.
