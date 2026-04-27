# CSCI 3081W - Project - "The Arena"

## Overview
The Arena is a web application that simulates various entities within an environment: robots, lights, water, and energy. Every entity has the ability to traverse the arena with a wide variety of motion types, from simple motions (back-and-forth, in a circle, bouncing off walls) to complex motions driven by the entity's status, nearby entities, or a combination of different motions.

A special motion type featured in this project is the ability of robots to have Braitenberg behaviors. This motion type can only be used by entities with two wheels and two sensors, which are set to read the distance from a given entity type. These robots move based on two things: their personality and entities targeted by their sensors. Depending on the personality (love, fear, aggression, and explore), a robot with a Braitenberg motion would react differently in the presence or absence of the entity it's searching for, adjusting the velocity of each individual wheel based on distance to the other entity.

As robots move around, they slowly drain energy until they run out. To prevent running out of energy, making contact with an energy entity will gradually recharge their battery. However, water entities will do the opposite and further drain the robot's battery. 

Aside from energy management, there is another threat to the robots: predators. These special robots will disguise themselves as another entity to evade detection. Once it hits another robot, it will reveal itself as a predator and start stealing the robot's energy. After completely draining the robot, the predator re-disguises itself to fool its next prey. 


![A screenshot of The Arena program while running](resources/arena_screenshot.png)
The Arena was developed by Adit Kadepurkar, Eric Kugel, Anthony Telnik, and Bailey Loso, building off the base code written by the CSCI 3081W staff.

## Developer Documentation

### Getting started
### Pre-requisites
  * [Git](https://git-scm.com/)

### Docker Pre-requisites
  * Windows 10 Home
    * Install [wsl2 and Ubuntu](https://www.youtube.com/watch?v=ilKQHAFeQR0&list=RDCMUCzLbHrU7U3cUDNQWWAqjceA&start_radio=1&t=7)
  * Install [Docker Desktop](https://hub.docker.com/?overlay=onboarding) from [Docker Hub](https://hub.docker.com/)
  * Linux
    * Use [docker group instead of sudo](https://www.digitalocean.com/community/tutorials/how-to-install-and-use-docker-on-ubuntu-18-04)

### Getting Started with Docker

1. Build docker image

    ```bash
    bin/build-env.sh
    ```

2. Run docker image

    ```bash
    #Usage bin/run-env.sh <port - optional(default 8081)>
    bin/run-env.sh
    ```
    
3. Build project web server (inside docker image) NOTE: You won't be able to `cd` here yet because the project directory does not exist. If you were able to launch the above commands you should now be inside the docker image. You can exit it with CTRL+D now.

    ```bash
    # Inside docker image
    make
    ```
    
4. Run web server (inside docker image)

    ```bash
    make run
    ```
    
5. Open up Firefox and browse to http://127.0.0.1:8081/

### High level architecture overview

The arena uses the strategy pattern for motion behavior and entity creation is handled centrally in the simulation model. This design allows our entities to make use of different motions at runtime without any developer overhead. This also makes it easy to extend the system with new entities and motions.

### Core Class Hierarchy

#### Entity Hierarchy(isn't exhaustive in class descriptions)
```mermaid
classDiagram
    class IEntity {
        <<interface>>
        +GetId() int
        +GetPosition() double*
        +GetSpeed() double
        +GetType() T
        +Update(dt) void
    }
    
    class EntityBase {
        -pos: Vector3
        -dir: Vector3
        -vel: Vector3
        -radius: double
        -motion: IMotion*
        +Update(dt) void
        #SetMotion(IMotion*) void
        #SetType(typeName, T) void
    }
    
    class Robot {
        #charge: double
        #capacity: double
        #sim: SimulationModel*
        +GetCharge() double
        +GetCapacity() double
        +SetCharge(double) void
        +Update(dt) void
    }
    
    class BraitenbergVehicle {
    }
    
    class Predator {
        -isAggressive_: bool
        -disguised_: bool
        +SetDisguised(bool) void
        +RevealPredator() void
        +Update(dt) void
    }
    
    class Light {
        +GetIntensity() double
    }
    
    class Energy {
        +GetRechargeAtPosition(pos, dt) double
    }
    
    class Water {
        +GetDrainAtPosition(pos, cap, dt) double
    }
    
    IEntity <|-- EntityBase
    EntityBase <|-- Robot
    Robot <|-- BraitenbergVehicle
    Robot <|-- Predator
    EntityBase <|-- Light
    EntityBase <|-- Energy
    EntityBase <|-- Water
```

[IEntity](include/core/IEntity.h) is the main interface that all simulation entities must implement so they have the core behaviors like:
- Position and direction tracking
- Speed getter
- Update function

[EntityBase](include/sim/entities/EntityBase.h) is a base implementation for entities that all other entities inherit from. This is just to simplfy the shared base code that can exist.

If you want to create a new Entity, you should inherit from EntityBase or directly implement IEntity. Refer to [Robot.h](include/sim/entities/Robot.h) or [EntityBase.h](include/sim/entities/EntityBase.h) for examples.

### Entity-Motion Relationship Diagram

This diagram shows how entities use motions and how they interact during simulation(as an aside, there are occasionally periods after pointers because I could not figure out how escape characters in mermaid work for this case):

```mermaid
classDiagram
    class SimulationModel {
        -entities: vector~IEntity*~
        -width: int
        -height: int
        -unordered_map~std::string, bool~ input_map
        +CreateEntity(data) IEntity*.
        +CreateMotion(data) IMotion*.
        +CreateScene(json) json
        +Update(dt) void
        +GetEntities() vector~IEntity*~
        +AddEntity(entity) void
    }
    
    class EntityBase {
        #motion: IMotion*
        #SetMotion(IMotion*) void
        +Update(dt) void
    }
    
    class IMotion {
        +Update(dt, vel, pos, outVel, outPos) void
        +GetSpeed() double
    }
    
    class Sensor {
        +GetReading(hostpos, hostdir, hostradius) double
    }
    
    class BraitenbergMotion {
        -leftSensor: Sensor
        -rightSensor: Sensor
    }
    
    SimulationModel "1" *-- "many" EntityBase : manages
    EntityBase "1" *-- "1" IMotion : uses
    BraitenbergMotion "1" *-- "2" Sensor : has
    Sensor "many" --> "1" BraitenbergMotion : detects
```

If you want to make a new motion you should refer to [Imotion.h](include/sim/motions/IMotion.h) and implement the interface. For more complex motions you can take a look at how the various Composite motions are implemented.

SimulationModel also has an ISimulationModel.h analogous to IEntity.h which can be used if much larger scale edits to the simulation want to be made(as in completely novel handling of various aspects of the simulation).

### Simulation Update Sequence

This sequence diagram shows how the simulation updates entities and their motions:

```mermaid
sequenceDiagram
    participant SM as SimulationModel
    participant Entity as EntityBase
    participant Motion as IMotion
    participant Sensor as Sensor
    
    SM->>SM: Update(dt)
    loop For each entity
        SM->>Entity: Update(dt)
        Entity->>Motion: Update(dt, vel, pos, outVel, outPos)
        alt Entity is Robot/BraitenbergVehicle(ie: motion is more complex)
            Motion->>Sensor: Read() for each sensor
            Sensor->>Sensor: Calculate distance to targets
            Motion->>Motion: Calculate wheel velocities
            Motion->>Motion: Update outVel, outPos
        else Entity is simple motion
            Motion->>Motion: Calculate outVel, outPos
        else Entity is composite motion
            Motion->>Motion: Weighting motion + Motion array to pick motion
            Motion->>Motion: Query motion for outVel, outPos
        end
        Motion-->>Entity: Updated velocity and position
        Entity->>Entity: Update internal pos/dir
    end
```

### Composite Motion Structure

This diagram shows how composite and weighted motions combine child motions:

```mermaid
classDiagram
    class CompositeMotion {
        #motions: vector~IMotion*~
        #currentIndex: int
        +Update(dt, vel, pos, outVel, outPos) void
        +GetMotions() vector~IMotion*~
    }

    class WeightedMotion {
        +Update(dt, vel, pos, outVel, outPos) void
        #GetWeights(pos) vector~double~
    }
    
    class PercentMotion {
        -percentages: double[]
        #GetWeights(pos) vector~double~ 
    }
    
    class ChargeLevelMotion {
        -thresholds: double[]
        #GetWeights(pos) vector~double~ 
    }
    
    class InverseWeightedMotion {
        -entityTypes: string[]
        -searchRadius: double
        #GetWeights(pos) vector~double~ 
    }
    
    class IMotion {
        <<interface>>
    }
    
    CompositeMotion "1" *-- "many" IMotion : contains
    WeightedMotion --|> CompositeMotion
    PercentMotion --|> WeightedMotion
    ChargeLevelMotion --|> WeightedMotion
    InverseWeightedMotion --|> WeightedMotion
```
The composite motion strategies act as a regular motion would using the(aptly named) composite pattern.

## How Motion Relates to Entities

When an entity is created, it receives an `IMotion*` in its constructor. During each simulation update(as described in [Simulation Update Sequence](#simulation-update-sequence)):

1. `SimulationModel::Update(dt)` calls `Update(dt)` on each entity
2. `EntityBase::Update(dt)` delegates the logic to `motion->Update(...)`
3. The motion strategy calculates new velocity and position
4. `EntityBase` updates its position and direction vectors

This decoupling allows any motion to be paired with any entity. For example, a Light entity can use BounceMotion, AroundMotion, or even a composite motion with weighted behaviors.

```cpp
// Example: Entity-Motion Relationship
EntityBase entity(pos, dir, radius, new BounceMotion(100.0));
// Later during simulation:
entity.Update(dt);  // → motion->Update(dt, ...)
```

### Creating a New Entity

Adding a new entity to the arena is very simple:

You can start by creating some entity that inherits from EntityBase

example:
```cpp
#ifndef YOUR_ENTITY_H_
#define YOUR_ENTITY_H_

#include "sim/entities/EntityBase.h"

class YourEntity : public EntityBase {
 public:
  YourEntity(Vector3 pos, Vector3 dir, double radius, IMotion* motion);
  
  virtual ~YourEntity() {}

  void Update(double dt) override;
};

#endif
```


Then just modify `SimulationModel::CreateEntity()` in [SimulationModel.cpp](src/sim/SimulationModel.cpp):
example:
```cpp
if (type == "yourentity") {
  motion = CreateMotion(pos, dir, radius, data["motion"]);
  entity = new YourEntity(pos, dir, radius, motion);
}
```

If you have done this correctly you should very easily be able to modify the json files and see your new entity come to life in the simulation visual. It should be able to use any motion that implements the IMotion interface.

### Creating a New Motion

To add a new motion strategy you should first create your motion class that implements the IMotion interface.

example:
```cpp
#ifndef YOUR_MOTION_H_
#define YOUR_MOTION_H_

#include "sim/motions/IMotion.h"

class YourMotion : public IMotion {
 public:
  YourMotion();
  
  virtual ~YourMotion() {}
  
  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel,
              Vector3& outPos) override;
};

#endif
```

Once you've done that it is the same as we did for the entity, just modify `SimulationModel::CreateMotion()` in [SimulationModel.cpp](src/sim/SimulationModel.cpp):

```cpp
if (motion_type == "yourmotion") {
  return new YourMotion();
}
```

### Understanding Composite Motions

Composite motions allow multiple motion strategies to influence an entity's movement simultaneously. This is a composite design pattern where the motions still are interfaced as if they were a single motion.

There is a default compositemotion that has all the motions applied in order and with equal weight.

example of the json:
```json
"motion": {
  "type": "composite",
  "children": [
    {"type": "bounce", "speed": 100.0},
    {"type": "around", "center": [400, 300, 0], "radius": 50, "speed": 75.0}
  ]
}
```

WeightedMotion is an abstract class that inherits from CompositeMotion and allows for more complex weightage patterns. The three that have been implemented so far are ChargeLevelMotion, PercentMotion, and InverseWeightedMotion. All of these provide different ways to weigh how much each action in a composite are actually used.

## User Documentation

### Docker Prerequisites
The Arena uses a Docker image to containerize all the dependencies needed to run this program, so Docker will need to be installed on the machine you run it on. 

Here are a few resources on how to install Docker on your operating system of choice:
  * Windows 10 Home
    * Install [WSL2 and Ubuntu](https://www.youtube.com/watch?v=ilKQHAFeQR0&list=RDCMUCzLbHrU7U3cUDNQWWAqjceA&start_radio=1&t=7)
    * Install [Docker Desktop](https://hub.docker.com/?overlay=onboarding) from Docker Hub
  * Linux
    * Use [docker group instead of sudo](https://www.digitalocean.com/community/tutorials/how-to-install-and-use-docker-on-ubuntu-18-04)
  * macOS
    * Install [Docker Desktop](https://docs.docker.com/desktop/setup/install/mac-install/) from dockerdocs
      

### Running *The Arena* 
#### Running with ```default.json```:
```bash
  docker run --rm -it -p <hostport>:<containerport> team-001-29/the_arena
```
* `hostport` can be any available port, but `containerport` must be the same as `hostport`.

#### Setting a built-in scene configuration (e.g., robots.json):
```bash
docker run --rm -it -p <hostport>:<containerport> team-001-29/the_arena data/scenes/<config_file.json>
```

Built-in scenes include:
* **default.json**: A scene showcasing each non-predator entity with a variety of motion types. Set in the "dunes" map.
* **simple.json**: A scene with one "aggression" Braitenberg robot and one light entity. Set in the "dunes" map.
* **composite.json**: A scene similar to the one above, but instead using a Braitenberg Vehicle with a composite motion containing every Braitenberg behavior type. Set in the "dunes" map.
* **robots.json**: A scene with four robots with a "simple" motion. Set in the "arena" map.
* **bv.json**: A scene containing four Braitenberg Vehicles (all containing different Braitenberg behavior motions) and one light entity. Set in the "dunes" map.
* **bv-energy.json**: A scene similar to the one described above, but the light is replaced by a moving energy entity. Set in the "dunes" map.
* **umn.json**: A scene with six robots using a "simple" motion. Set in an arena made from a satellite view of the University of Minnesota campus. 

#### Setting a custom scene configuration:
```bash
docker run --rm -it -p <hostport>:<containerport> -v /path/to/your/folder:/home/user/repo/data/scenes team-001-29/the_arena data/scenes/<custom_config_file.json>
```

*The Arena* can then be accessed on your machine at `http://localhost:<hostport>`.


### Scene Configuration
Without an arena or entities, the simulation would be a blank screen; this is where scene configuration files come in. *The Arena* uses JSON files in order to specify the following properties:
* The **Arena**:
    *  **location** – A location in terms of longitude and latitude.
    * **width** – The width of the arena.
    * **height** – The height of the arena.
    * **entities** – A list of entities.

* **Entities**:
    * **type** - The type of entity.
      * robot
      * bv (Braitenberg Vehicle)
      * predator
      * light
      * energy
      * water
    * **image** — Path to an image stored in the web directory.
      * See the [Entity Visuals](#entity_visuals) section.
    * **motion** – Specifies the kind of movement done by the entity. More details in the [motions](#motions) section.
    * **position** - The location of the robot in 3D space [x, y, z].
    * **direction** - The orientation of the entity in 3D space [x_dir, y_dir, z_dir].
      * Note: each value is bound between the values -1 and 1.
    * **radius** - The size of the entity's bounding sphere.
    * **capacity (Robots, Predators, and Braitenberg Vehicles)** – The amount of electric charge that a given robot starts out with. *Note: This is NOT a maximum, and it is possible to exceed this value through gaining electric charge.*
    
  This list is not exhaustive. Some properties are only used with specific entity/motion types, so unlisted properties here will be explained in their respective [*Motions*](#motions)/[*Entities*](#entities) section.
  <br>
  The example below shows the general form for a configuration file:

```json
// default.json, but modified to include a predator entity
{
    "map" : "/assets/maps/dunes.png",
    "width" : 1600,
    "height" : 800,
    "entities" : [
        {
            "type" : "robot", 
            "image" : "/assets/robot_pack/robot_green.png",
            "motion": {"type": "default"},
            "position" : [200.0, 500.0, 0], 
            "direction" : [0.0, -1.0, 0], 
            "speed": 100.0, 
            "radius" : 30.0,
            "capacity": 50.0
        },
        {
            "type" : "robot", 
            "image" : "/assets/robot_pack/robot_red.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [300.0, 100.0, 0], 
            "direction" : [1.0, 1.0, 0], 
            "speed": 100.0, 
            "radius" : 30.0,
            "capacity": 100.0
        },
        {
            "type" : "robot", 
            "image" : "/assets/robot_pack/robot_blue.png",
            "motion": {"type": "keyboard", "keys": ["w", "d", "s", "a"], "speed" : 50.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 30.0,
            "capacity": 75.0
        },
        {
            "type" : "bv", 
            "image" : "/assets/robot_pack/robot_3Dyellow.png",
            "motion": {"type": "inverse-weighted", "entity-type": ["water", "energy", "light", "robot", "predator"], "search-radius": 500,
                "children" : [
                    {"type": "braitenberg_behavior", "behavior": "fear", "target": "water", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "aggression", "target": "energy", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "explore", "target": "light", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "love", "target": "robot", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "fear", "target": "predator", "speed" : 100.0, "maxSpeed" : 50.0}
                ]
            },
            "position" : [800.0, 100.0, 0], 
            "direction" : [-1.0, 0.0, 0],
            "radius" : 30.0,
            "capacity": 50.0
        },
        {
            "type" : "bv", 
            "image" : "/assets/robot_pack/robot_3Dblue.png",
            "motion": {"type": "composite",
                "children" : [
                    {"type": "braitenberg_behavior", "behavior": "fear", "target": "water", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "aggression", "target": "energy", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "explore", "target": "light", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "love", "target": "robot", "speed" : 100.0, "maxSpeed" : 50.0},
                    {"type": "braitenberg_behavior", "behavior": "fear", "target": "predator", "speed" : 100.0, "maxSpeed" : 50.0}
                ]
            },
            "position" : [1400.0, 600.0, 0], 
            "direction" : [-1.0, 0.0, 0],
            "radius" : 30.0,
            "capacity": 75.0
        },
        {
            "type" : "predator",
              "image" : "/assets/sprites/robot1.png",
              "disguise" : {"type" : "light"},
              "motion": {"type": "bounce", "speed" : 100.0},
              "speed": 100.0, 
              "position": [200.0, 400.0, 0],
              "direction": [-1.0, 0.0, 0],
              "radius": 40.0,
              "capacity": 100.0
        },
        {
            "type" : "energy", 
            "image" : "/assets/sprites/energy.png",
            "motion": {"type": "around", "center": [900.0, 250.0, 0], "radius" : 100.0, "speed" : 100.0},
            "position" : [300.0, 350.0, 0], 
            "direction" : [1.0, 0.0, 0], 
            "speed": 0.0, 
            "radius" : 35.0
        },
        {
            "type" : "water",
            "image" : "/assets/sprites/water.jpg",
            "motion": {"type": "default"},
            "position" : [1200.0, 600.0, 0],
            "direction" : [-1.0, 0.0, 0],
            "speed": 0.0,
            "radius" : 30.0
        },
        {
            "type" : "light",
            "image" : "/assets/sprites/light.png",
            "motion": {"type": "around", "center": [900.0, 250.0, 0], "radius" : 100.0, "speed" : 100.0},
            "position" : [1000.0, 250.0, 0],
            "direction" : [-1.0, 0.0, 0],
            "radius" : 50.0
        },
        {
            "type" : "bv", 
            "image" : "/assets/robot_pack/robot_3Dyellow.png",
            "motion": {"type": "braitenberg_behavior", "behavior": "aggression", "target": "light", "speed" : 100.0},
            "position" : [500.0, 350.0, 0], 
            "direction" : [-1.0, 0.0, 0],
            "radius" : 30.0,
            "capacity": 50.0
        },
        {
            "type" : "light", 
            "image" : "/assets/sprites/light.png",
            "motion": {"type": "default"},
            "position" : [400.0, 300.0, 0], 
            "direction" : [1.0, 0.0, 0], 
            "speed": 0.0, 
            "radius" : 50.0
        }
    ]
}
```
<br>

#### Entities {#entities}

##### robot: 
Serves as the base for the Braitenberg and Predator robots, as well as existing as a standalone entity. Robots start out with a fixed amount of charge, and they lose charge as they move around. They can replenish this charge by maintaining contact with an Energy entity, where it gains more charge the longer it touches the Energy. It takes 5 seconds for a Robot to charge from empty to full in this way. *For future entity descriptions, mentions of "Robot" will refer to entities with the Robot, Braitenberg Vehicle, and Predator entity types.*


##### braitenberg vehicle (bv): 
Functionally, Braitenberg Vehicles act identically to the base Robot entity. This is a holdover from the first iteration of *The Arena*, where only Braitenberg Vehicles could move using Braitenberg behaviors (now Braitenberg motion).


##### predator: 
Predators use the same charge mechanic as the base Robot, but it can also replenish its charge through stealing another Robot's charge. Stealing charge acts in the exact same way a Robot gains charge from an Energy entity. Additionally, Predators have the optional ability to disguise themselves as another entity—preventing them from being discovered by sensors. If the Predator has an "aggression" Braitenberg motion, it will discard its disguise until the preyed-upon Robot has been completely drained by the Predator, allowing it to re-apply its disguise.
```json
"disguise": {"type": "energy"}
```
  * `disguise` – Specifies the entity type to disguise the Predator as. 



##### light: 
Gives off a light that can be detected by sensors on another entity.



##### energy: 
Similarly to the Light entity, Energy entities produce "electromagnetic radiation," which can be detected by sensors on another entity. However, sensors cannot distinguish between Energy and Light entities until they are close enough.

##### water: 
Water entities serve as obstacles for Robot entities. When a Robot comes into contact with Water, it will start losing charge at a constant rate until the Robot gets away.

<br>

#### Motions {#motions}

##### default: The entity does not move.
```json
"motion": {"type": "default"}
```


##### around: 
The entity will travel at a constant speed in a circle centered on a point in the arena.
```json
"motion": {"type": "around", 
          "center": [900.0, 250.0, 0], 
          "radius": 100.0, 
          "speed": 100.0}
```
  * `center` – A point within the bounds of the arena that the entity will circle around.
  * `radius` – The radius of the circle from `center`.
  * `speed` – The speed traveled around the circle. If `speed` is positive, the entity travels clockwise, and it will travel counterclockwise if `speed` is negative.


##### back_and_forth: 
The entity will travel between two points at a constant speed.
```json
"motion": {"type": "back_and_forth", 
          "points" : [[1200.0, 600.0, 0], [1200.0, 100.0, 0]], 
          "speed" : 100.0}
```
  * `points` – Two 3D coordinates (x, y, z) that the entity will move between.


##### bounce:
*This motion can also be referenced as `simple`* 
Once the entity collides with the wall, it will bounce off the wall at the same angle, preserving its speed. 
```json
"motion": {"type": "bounce", 
          "speed" : 100.0}
```

##### braitenberg_behavior: {#BraitenbergBehavior}
This motion type is restricted to only robots with two sensors and two wheels, as they are core components needed to simulate Braitenberg behaviors. First, it will find the closest entity of the `target` type, which it detects using its sensors. It will then use the sensor readings to individually adjust the velocities of both wheels. How these adjustments are calculated depends on the `behavior` assigned to the robot. 
```json
"motion": {"type": "braitenberg_behavior", 
          "behavior": "aggression", 
          "target": "light", 
          "speed" : 50,
          "max-speed": 200} 
```
* `behavior` – Determines how the robot will react to sensing the targeted entity. There are four different Braitenberg behaviors:
  * **explore**: It seeks out target entity types but will steer away as it gets closer.
  * **love**: Similar to the *explore* behavior, but the entity will simply slow down to admire the target from a distance.
  * **fear**: The entity immediately steers away to avoid target entities.
  * **aggression**: It will move faster as the target entity type gets closer, causing the robot to ram into the target.
* `target` – The type of entity that the robot's sensors will search for and detect.

![A diagram showing how each Braitenberg behavior reacts to its target](/resources/sensor_motor.png)

##### keyboard:
The entity will move in response to keyboard inputs from the user.
```json
"motion": {"type": "keyboard", 
          "keys": ["w", "d", "s", "a"], 
          "speed" : 50.0}
```
* `keys` – The keys corresponding to moving the entity up, right, down, and left, in that order. 

#### Composite Motions
Rather than picking a single motion type, composite motions allow an entity to run multiple motions at once. Each child motion is assigned a weight that determines how much it contributes to the entity's overall movement, where a weight of 0.0 disables a motion entirely. The main difference in the types below is how they implement this weight system.

##### composite:
Although it does not add movement of its own, this motion can store any number of other motion types within itself, allowing for more complex entity movements. With composite motions, each motion contained within it is given an equal weight for controlling the entity's motion.
```json
"motion": {"type": "composite",
          "children": [
            {"type": "braitenberg_behavior", "behavior": "fear", "target": "water", "speed" : 100.0, "maxSpeed" : 50.0},
            {"type": "braitenberg_behavior", "behavior": "aggression", "target": "energy", "speed" : 100.0, "maxSpeed" : 50.0},
            {"type": "braitenberg_behavior", "behavior": "explore", "target": "light", "speed" : 100.0, "maxSpeed" : 50.0},
            {"type": "bounce", "speed": 50.0}
          ]}
```
* `children` – A list of *motion* properties. This property is implemented similarly for the other composite-style motions below. 

##### charge_level:
A weighted composite motion that will prioritize different motion types based on the entity's current electric charge level. *Note: Because this motion depends on electric charge, it is strongly suggested to only assign robots this type.*
```json
"motion": {"type": "charge-level", 
          "thresholds": [10.0, 25.0, 50.0], 
          "children": [
            {"type": "braitenberg_behavior", "behavior": "aggression", "target": "energy", "speed": 300.0},
            {"type": "bounce", "speed": 100},
            {"type": "around", "center": [255.0, 300.0], "radius": 60.0, "speed": 75.0}
          ]}
```
* `thresholds` – Thresholds that a robot entity's charge level needs to be less than or equal to in order to activate a particular motion. The order of threshold values corresponds to the order of motions listed within `charge-level`.

##### inverse-weighted:
A weighted composite motion that prioritizes motion types inversely proportional to their associated entity's distance. The closer the target, the higher the weight given to that motion.
```json
"motion": {"type": "inverse-weighted", 
          "entity-type": ["water", "energy", "light", "robot", "predator"], "search-radius": 500,
          "children" : [
              {"type": "braitenberg_behavior", "behavior": "fear", "target": "water", "speed" : 100.0, "maxSpeed" : 50.0},
              {"type": "braitenberg_behavior", "behavior": "aggression", "target": "energy", "speed" : 100.0, "maxSpeed" : 50.0},
              {"type": "braitenberg_behavior", "behavior": "explore", "target": "light", "speed" : 100.0, "maxSpeed" : 50.0},
              {"type": "braitenberg_behavior", "behavior": "love", "target": "robot", "speed" : 100.0, "maxSpeed" : 50.0},
              {"type": "braitenberg_behavior", "behavior": "fear", "target": "predator", "speed" : 100.0, "maxSpeed" : 50.0}
          ]}
```
* `entity-type` – The entity types that influence the weights for child motions in the same order position. 
* `search-radius` – The distance that a target entity must be within for it to be included in the inverse-weight calculation. *NOTE: If there are no valid targets across all child motions, this motion will default to an equal distribution.*

##### percent:
A weighted composite motion that assigns each child motion an explicit percentage of influence over the entity's overall movement.
```json
"motion": {"type": "percent",
          "percentages": [0.4, 0.6],
          "children": [
            {"type": "bounce", "speed": 100},
            {"type": "braitenberg_behavior", "behavior": "explore", "target": "light", "speed": 200}
          ]}
```
* `percentages` – The percentage weights to be assigned to each motion. Any extra percentage values are discarded, and values should add up to 1.0.

#### Default Map Backgrounds
When selecting the map image, use a value with `"/assets/maps/<selected_map>"` in the `map` arena parameter.
* **arena.png**
![arena.png](apps/web-app/web/assets/maps/arena.png)
* **dunes.png** 
![dunes.png](apps/web-app/web/assets/maps/dunes.png)
* **umn.png**
![umn.png](apps/web-app/web/assets/maps/umn.png)

#### Default Entity Sprites {#entity_visuals}
These images are provided to represent the different entities within the simulation.
##### Basic Robots
To use these robots, use a value with `"/assets/robot_pack/<selected_image>"` in the `image` parameter for the entity.
| **robot_3Dblue.png** | **robot_3Dgreen.png** | **robot_3Dred.png** |
|---|---|---|
| ![A basic blue robot with eyes](apps/web-app/web/assets/robot_pack/robot_3Dblue.png) | ![A basic green robot with eyes](apps/web-app/web/assets/robot_pack/robot_3Dgreen.png) | ![A basic red robot with eyes](apps/web-app/web/assets/robot_pack/robot_3Dred.png) |
| **robot_3Dyellow.png** | **robot_blue.png** | **robot_green.png** |
| ![A basic yellow robot with eyes](apps/web-app/web/assets/robot_pack/robot_3Dyellow.png) | ![A basic blue robot](apps/web-app/web/assets/robot_pack/robot_blue.png) | ![A basic green robot](apps/web-app/web/assets/robot_pack/robot_green.png) |
| **robot_red.png** |
| ![A basic red robot](apps/web-app/web/assets/robot_pack/robot_red.png)

<br>

For both sections below, use a value with `"/assets/sprites/<selected_image>"` in the `image` parameter for entities.
    
##### Detailed Robots
| **robot1.png** | **robot2.png** | **robot3.png** |
|---|---|---|
| ![A red futuristic robot vehicle](apps/web-app/web/assets/sprites/robot1.png) | ![A white and orange robot vehicle](apps/web-app/web/assets/sprites/robot2.png) | ![An orange and blue robot vehicle](apps/web-app/web/assets/sprites/robot3.png) |
| **robot4.png** | **drone.png** |
| ![A more detailed blue robot vehicle](apps/web-app/web/assets/sprites/robot4.png) | ![A white drone with 4 motors](apps/web-app/web/assets/sprites/drone.png)

##### Other Entities
| **blue_light.png** | **energy.png** | **light.png** |
|---|---|---|
| ![A bright blue light orb](apps/web-app/web/assets/sprites/blue_light.png) | ![A battery with yellow accents](apps/web-app/web/assets/sprites/energy.png) | ![A bright yellow light orb](apps/web-app/web/assets/sprites/light.png) |
| **water.png** |  |
| ![A sprite of blue water](apps/web-app/web/assets/sprites/water.jpg) |

