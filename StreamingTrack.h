// Copyright 2025 aatran

#ifndef STREAMINGTRACK_H_
#define STREAMINGTRACK_H_

#include <string>
#include "SongRecording.h"

namespace csce240_programming_assignment_5 {

class StreamingTrack : public SongRecording {
 public:
  StreamingTrack(const std::string& title = "untitled",
                 const std::string& primary_artist = "unknown",
                 int track_length = 0,
                 int num_artists = 1,
                 const std::string& primary_genre = "pop",
                 int streams = 0);

  StreamingTrack(const StreamingTrack& other);
  StreamingTrack(const SongRecording& song,
                 const std::string& primary_genre = "pop",
                 int streams = 0);

  StreamingTrack& operator=(const StreamingTrack& other);
  ~StreamingTrack();

  int GetStreams() const;
  void SetStreams(int streams);
  void AddStreams(int amount);

  int GetNumGenres() const;
  std::string GetGenre(int index = 1) const;
  bool IsGenre(const std::string& genre) const;
  void AddGenre(const std::string& genre);
  void RemoveGenre(const std::string& genre);

 private:
  int streams_;
  std::string* genres_;
  int num_genres_;
};

}

#endif
