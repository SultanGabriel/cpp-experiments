//
// Created by sulta on 18/10/2026.
//

#ifndef SX_WORLD_SPHERE_WORKSPACE_GAME_CONTROLLER_H
#define SX_WORLD_SPHERE_WORKSPACE_GAME_CONTROLLER_H

// application/game_controller.h
#pragma once

class GameController
{

    // It handles:
    //
    // • opening and closing saves;
    // • receiving UI commands;
    // • calling the engine;
    // • exposing view-ready data to widgets;
    // • translating engine errors into UI-friendly messages;
    // • notifying the UI when state changes.
  };





// #include "application_state.h"
//
// #include <QObject>
// #include <memory>
//
// class GameEngine;
// class SaveCreationService;
// struct NewSaveDraft;
// struct SaveSummary;
//
// class GameController final : public QObject
// {
//     Q_OBJECT
//
// public:
//     explicit GameController(QObject* parent = nullptr);
//     ~GameController() override;
//
//     enum class State {
//         MainMenu,
//         CreatingSave,
//         LoadingSave,
//         InGame,
//         Error
//     };
//     Q_ENUM(State)
//
//     State state() const noexcept;
//
// public slots:
//     void beginNewGame();
//     void createSave(const NewSaveDraft& draft);
//     void loadSave(const QString& savePath);
//     void leaveGame();
//     void advanceHour();
//
//     signals:
//         void stateChanged(State state);
//
//     void saveCreated(const QString& savePath);
//     void sessionReady(const SaveSummary& summary);
//     void gameStateChanged(const SaveSummary& summary);
//
//     void operationFailed(const QString& operation,
//                          const QString& message);
//
// private:
//     void transitionTo(State next);
//     bool canTransition(State from, State to) const;
//
//     State m_state = State::MainMenu;
//     std::unique_ptr<GameEngine> m_engine;
// };
//
#endif //SX_WORLD_SPHERE_WORKSPACE_GAME_CONTROLLER_H
