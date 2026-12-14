#!/usr/bin/node
const request = require('request');

const movieId = process.argv[2];
const filmUrl = `https://swapi-api.hbtn.io/api/films/${movieId}/`;

// Fetches the name of one character, wrapped in a Promise
const getName = (url) => new Promise((resolve, reject) => {
  request(url, (error, response, body) => {
    if (error) return reject(error);
    resolve(JSON.parse(body).name);
  });
});

request(filmUrl, (error, response, body) => {
  if (error) return console.error(error);
  const characters = JSON.parse(body).characters;
  // Promise.all keeps the order of the "characters" list
  Promise.all(characters.map(getName))
    .then((names) => names.forEach((name) => console.log(name)))
    .catch((err) => console.error(err));
});
