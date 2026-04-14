import sim

model = sim.SimulationModel('../build/lib/libsimShared.so')
model.CreateScene({"map" : "/assets/texture/umn.png", "width" : 1600, "height" : 800, "entities" : []})
entity = model.CreateEntity({"type" : "robot", "motion": {"type" : "simple", "speed" : 100.0}, "position" : [100.0, 100.0, 0], "direction" : [1.0, 0.0, 0], "speed": 100.0, "radius" : 50.0})
model.AddEntity(entity)

for e in model.GetEntities():
    print(e.GetName())
    print(e.GetPosition())
    print(e.GetDirection())
print(entity.GetName())

for i in range(0,10):
    model.Update(0.01)

for e in model.GetEntities():
    print(e.GetName())
    print(e.GetId())
    print(e.GetPosition())
    print(e.GetDirection())
    print(e.GetSpeed())
    print(e.GetRadius())