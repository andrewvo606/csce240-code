// Copyright 2025 aatran

#include "SongRecording.h"

namespace csce240_programming_assignment_5 {

SongRecording::SongRecording(const std::string& title,
                             const std::string& primary_artist,
                             int track_length,
                             int num_artists) {
  if (num_artists < 1) num_artists = 1;
  if (track_length < 0) track_length = 0;

  title_ = "untitled";
  SetTitle(title);

  num_artists_ = num_artists;
  track_length_ = track_length;

  artists_ = new std::string[num_artists_];

  std::string pa = primary_artist;
  if (pa.size() < 1) pa = "unknown";
  
  for (int i = 0; i < num_artists_; i++) {
    artists_[i] = pa;
  }  
}

SongRecording::SongRecording(const SongRecording& other) {
  title_ = other.title_;
  num_artists_ = other.num_artists_;
  track_length_ = other.track_length_;

  if (num_artists_ < 1) num_artists_ = 1;

  artists_ = new std::string[num_artists_];
  for (int i = 0; i < num_artists_; i++) {
    artists_[i] = other.artists_[i];
  }
}

SongRecording& SongRecording::operator=(const SongRecording& other) {
  if (this != &other) {
    title_ = other.title_;
    track_length_ = other.track_length_;

    if (num_artists_ != other.num_artists_) {
      delete[] artists_;
      num_artists_ = other.num_artists_;
      if (num_artists_ < 1) num_artists_ = 1;
      artists_ = new std::string[num_artists_];
    }

    for (int i = 0; i < num_artists_; i++) {
      artists_[i] = other.artists_[i];
    }
  }
  return *this;
}

SongRecording::~SongRecording() {
  delete[] artists_;
}

std::string SongRecording::GetTitle() const {
  return title_;
}

void SongRecording::SetTitle(const std::string& title) {
  if (title.size() >= 1) title_ = title;
}

int SongRecording::GetNumArtists() const {
  return num_artists_;
}

void SongRecording::SetNumArtists(int num_artists) {
  if (num_artists < 1) return;

  if (num_artists == num_artists_) return;

  std::string* new_arr = new std::string[num_artists];
  int limit = num_artists < num_artists_ ? num_artists : num_artists_;

  for (int i = 0; i < limit; i++) {
    new_arr[i] = artists_[i];
  }
  for (int i = limit; i < num_artists; i++) {
    new_arr[i] = "";
  }

  delete[] artists_;
  artists_ = new_arr;
  num_artists_ = num_artists;
}

void SongRecording::SetArtist(const std::string& artist, int index) {
  if (artist.size() < 1) return;
  if (index < 1 || index > num_artists_) return;
  artists_[index - 1] = artist;
}

std::string SongRecording::GetArtist(int index) const {
  if (index < 1 || index > num_artists_) return "out of bounds";
  return artists_[index - 1];
}

int SongRecording::GetTrackLength() const {
  return track_length_;
}

void SongRecording::SetTrackLength(int track_length) {
  if (track_length >= 0) track_length_ = track_length;
}

}
