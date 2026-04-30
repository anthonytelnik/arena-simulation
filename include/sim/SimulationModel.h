/**
 * @file SimulationModel.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef SIMULATION_MODEL_H_
#define SIMULATION_MODEL_H_

#include "core/ISimulationModel.h"
#include "sim/motions/IMotion.h"

class SimulationModel : public ISimulationModel {
 public:
  /**
   * @brief Simulation model constructor.
   */
  SimulationModel() {};

  /**
   * @brief Virtual destructor is needed for dynamic memory management in
   * inherited classes.
   */
  virtual ~SimulationModel() {};

  /**
   * @brief Creates a scene for a simulation (e.g. sets boundaries and initial
   * entities).
   * @param data Data structure that stores scene data using json library.
   * @return Modifications to the scene based on the simulation.
   */
  virtual json CreateScene(const json& data);

  /**
   * @brief Updates a simulation by incrementing the time, and removes
   * destroyed robots from the simulation.
   * @param dt A time delta from the last time Update was called.
   */
  virtual void Update(double dt);

  /**
   * @brief Helper function to recursively create IMotions from a json.
   * @param motionjson Data structure for a potentially nested motion.
   */
  virtual IMotion* CreateMotion(Vector3 pos, Vector3 dir, double radius,
                                const json& motionjson) const;

  /**
   * @brief Creates an entity based on json data structure.
   * @param data Data structure for an entity.
   */
  virtual IEntity* CreateEntity(const json& data) const;

  /**
   * @brief Adds an entity to the simulation model.
   * @param entity An entity object.
   */
  virtual void AddEntity(IEntity* entity);

  /**
   * @brief Removes an entity from the simulation model.
   * @param entity An entity object.
   */
  virtual void RemoveEntity(IEntity* entity);

  /**
   * @brief Handles input events (e.g. keyboard or mouse input).  Events can
   * also be generic external input.
   * @param event The event name.
   * @param data Additional event data.
   */
  virtual void HandleEvent(const std::string& event, const json& data);

  /**
   * @brief Gets the current input map, which is a mapping of keyboard keys to
   * whether or not they are currently pressed.  This is used for robot input.
   * @return The current input map.
   */
  const std::unordered_map<std::string, bool>& GetInputMap() const {
    return input_map;
  }

  /**
   * @brief Gets all the entities in the simulation.
   * @return A vector of entities.
   */
  const std::vector<IEntity*>& GetEntities() const { return entities; }

 private:
  int width;
  int height;
  std::vector<IEntity*> entities;
  // this method makes it easier to scale and is
  // able to handle robots with overlapping input
  // keys efficiently(for whatever reason). All
  // keyboard robots have a R/O view of this map.
  std::unordered_map<std::string, bool> input_map;
};

#endif