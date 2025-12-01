// Copyright 2025 aatran

#include "StreamingTrack.h"

namespace csce240_programming_assignment_5 {

StreamingTrack::StreamingTrack(const std::string& title,
                               const std::string& primary_artist,
                               int track_length,
                               int num_artists,
                               const std::string& primary_genre,
                               int streams)
  : SongRecording(title, primary_artist, track_length, num_artists) {
  if (streams < 0) streams = 0;
  streams_ = streams;

  num_genres_ = 1;
  genres_ = new std::string[1];
  genres_[0] = primary_genre;
}

StreamingTrack::StreamingTrack(const StreamingTrack& other)
  : SongRecording(other) {
  streams_ = other.streams_;
  num_genres_ = other.num_genres_;

  if (num_genres_ == 0) {
    genres_ = 0;
  } else {
    genres_ = new std::string[num_genres_];
    for (int i = 0; i < num_genres_; i++) {
      genres_[i] = other.genres_[i];
    }
  }
}

StreamingTrack::StreamingTrack(const SongRecording& song,
                               const std::string& primary_genre,
                               int streams)
  : SongRecording(song) {
  if (streams < 0) streams = 0;
  streams_ = streams;

  num_genres_ = 1;
  genres_ = new std::string[1];
  genres_[0] = primary_genre;
}

StreamingTrack& StreamingTrack::operator=(const StreamingTrack& other) {
  if (this != &other) {
    SongRecording::operator=(other);

    streams_ = other.streams_;

    if (num_genres_ != other.num_genres_) {
      delete[] genres_;
      num_genres_ = other.num_genres_;
      if (num_genres_ == 0) {
        genres_ = 0;
      } else {
        genres_ = new std::string[num_genres_];
      }
    }

    for (int i = 0; i < num_genres_; i++) {
      genres_[i] = other.genres_[i];
    }
  }
  return *this;
}

StreamingTrack::~StreamingTrack() {
  delete[] genres_;
}

int StreamingTrack::GetStreams() const {
  return streams_;
}

void StreamingTrack::SetStreams(int streams) {
  if (streams >= 0) streams_ = streams;
}

void StreamingTrack::AddStreams(int amount) {
  if (amount >= 0) streams_ += amount;
}

int StreamingTrack::GetNumGenres() const {
  return num_genres_;
}

std::string StreamingTrack::GetGenre(int index) const {
  if (index < 1 || index > num_genres_) return "out of bounds";
  return genres_[index - 1];
}

bool StreamingTrack::IsGenre(const std::string& genre) const {
  for (int i = 0; i < num_genres_; i++) {
    if (genres_[i] == genre) return true;
  }
  return false;
}

void StreamingTrack::AddGenre(const std::string& genre) {
  if (IsGenre(genre)) return;

  std::string* new_arr = new std::string[num_genres_ + 1];
  for (int i = 0; i < num_genres_; i++) {
    new_arr[i] = genres_[i];
  }

  new_arr[num_genres_] = genre;

  delete[] genres_;
  genres_ = new_arr;
  num_genres_++;
}

void StreamingTrack::RemoveGenre(const std::string& genre) {
  int index = -1;
  for (int i = 0; i < num_genres_; i++) {
    if (genres_[i] == genre) index = i;
  }

  if (index == -1) return;

  if (num_genres_ == 1) {
    delete[] genres_;
    genres_ = 0;
    num_genres_ = 0;
    return;
  }

  std::string* new_arr = new std::string[num_genres_ - 1];
  int pos = 0;

  for (int i = 0; i < num_genres_; i++) {
    if (i != index) {
      new_arr[pos] = genres_[i];
      pos++;
    }
  }

  delete[] genres_;
  genres_ = new_arr;
  num_genres_--;
}

}
