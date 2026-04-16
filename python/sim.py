from ctypes import *
import ctypes

import json

class Entity:
    def __init__(self, lib, entity):
        self.lib = lib
        self.entity = entity

    def GetName(self):
        self.lib.getEntityName.restype = c_char_p
        name = self.lib.getEntityName(self.entity).decode("utf-8")
        return name
    
    def GetId(self):
        self.lib.getEntityId.restype = c_int32
        return self.lib.getEntityId(self.entity)
    
    def GetVector(self, function):
        function.argtypes = [c_void_p, POINTER(c_double)]
        vec = (c_double * 3)()
        function(self.entity, vec)
        return list(vec)
    
    def GetPosition(self):
        return self.GetVector(self.lib.getEntityPosition)

    def GetDirection(self):
        return self.GetVector(self.lib.getEntityDirection)
    
    def GetRadius(self):
        self.lib.getEntityRadius.restype = c_double
        return self.lib.getEntityRadius(self.entity)
    
    def GetSpeed(self):
        self.lib.getEntitySpeed.restype = c_double
        return self.lib.getEntitySpeed(self.entity)

    def GetType(self):
        self.lib.getEntityType.restype = c_char_p
        return self.lib.getEntityType(self.entity).decode("utf-8")

    def Update(self, dt):
        self.lib.updateEntity.argtypes = [c_void_p, c_double]
        self.lib.updateEntity(self.entity, dt)

class SimulationModel:
    def __init__(self, libpath):
        self.lib = cdll.LoadLibrary(libpath)
        self.lib.createSimulationModel.restype = POINTER(c_void_p)
        self.obj = self.lib.createSimulationModel()

    def Update(self, dt):
        self.lib.update.argtypes = [c_void_p, c_double]
        self.lib.update(self.obj, dt)

    def CreateScene(self, object):
        self.lib.createScene(self.obj, json.dumps(object).encode('utf-8'))

    def CreateEntity(self, object):
        self.lib.createEntity.restype = POINTER(c_void_p)
        entity = self.lib.createEntity(self.obj, json.dumps(object).encode('utf-8'))
        if bool(entity):
            return Entity(self.lib, entity)
        else:
            return None

    def AddEntity(self, entity):
        self.lib.addEntity(self.obj, entity.entity)

    def HandleEvent(self, event, object):
        self.lib.handleEvent(self.obj, event.encode('utf-8'), json.dumps(object).encode('utf-8'))

    def GetEntities(self):
        numEntities = self.lib.getNumEntities(self.obj)
        self.lib.getEntity.restype = POINTER(c_void_p)
        entities = []
        for i in range(0, numEntities):
            entities.append(Entity(self.lib, self.lib.getEntity(self.obj, i)))
        return entities

# model = SimulationModel('base_code/build/lib/libsimShared.so')
# entity = model.CreateEntity([124, {"abc" : 123}])
# model.AddEntity(entity)
# for e in model.GetEntities():
#     print(e.GetName())
#     print(e.GetPosition())
#     print(e.GetDirection())
# print(entity.GetName())

# for i in range(0,10):
#     model.Update(0.01)

# for e in model.GetEntities():
#     print(e.GetName())
#     print(e.GetId())
#     print(e.GetPosition())
#     print(e.GetDirection())
#     print(e.GetSpeed())
#     print(e.GetRadius())
