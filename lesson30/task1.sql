CREATE TABLE IF NOT EXISTS Artists (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL
);

CREATE TABLE IF NOT EXISTS Genres (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS Artist_Genres (
    artist_id INTEGER REFERENCES Artists(id) ON DELETE CASCADE,
    genre_id INTEGER REFERENCES Genres(id) ON DELETE CASCADE,
    CONSTRAINT pk_artist_genres PRIMARY KEY (artist_id, genre_id)
);

CREATE TABLE IF NOT EXISTS Albums (
    id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    release_year INTEGER CHECK (release_year > 1900)
);

CREATE TABLE IF NOT EXISTS Artist_Albums (
    artist_id INTEGER REFERENCES Artists(id) ON DELETE CASCADE,
    album_id INTEGER REFERENCES Albums(id) ON DELETE CASCADE,
    CONSTRAINT pk_artist_albums PRIMARY KEY (artist_id, album_id)
);

CREATE TABLE IF NOT EXISTS Tracks (
    id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    duration INTEGER NOT NULL CHECK (duration > 0),
    album_id INTEGER NOT NULL REFERENCES Albums(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS Compilation (
    id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    release_year INTEGER CHECK (release_year > 1900)
);

CREATE TABLE IF NOT EXISTS Compilation_Tracks (
    compilation_id INTEGER REFERENCES Compilation(id) ON DELETE CASCADE,
    track_id INTEGER REFERENCES Tracks(id) ON DELETE CASCADE,
    CONSTRAINT pk_compilation_tracks PRIMARY KEY (compilation_id, track_id)
);
